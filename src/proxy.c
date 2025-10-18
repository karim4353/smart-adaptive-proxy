/*
 * Minimal TCP proxy with adaptation hooks.
 *
 * Features:
 * - accept client connections, connect to backend, forward both ways
 * - listens for UDP radio metrics on CTRL_PORT and updates decision engine
 * - uses decision_engine to adjust sndbuf and toggles a simple compression flag
 *
 * This is a minimal POC; TODO items mark security and production work.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>

#include "config.h"
#include "decision_engine.h"
#include "adapter_tls.h"

/* globals */
static int running = 1;
static int metrics_udp_port = CTRL_PORT;
static int metrics_listen_port = 9100;

/* forward */
void *client_handler(void *arg);

void sigint_handler(int s) {
    running = 0;
}

static void *metrics_receiver(void *arg) {
    int port = metrics_udp_port;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr))<0) {
        perror("metrics udp bind");
        return NULL;
    }
    while (running) {
        char buf[256];
        struct sockaddr_in raddr;
        socklen_t len = sizeof(raddr);
        int n = recvfrom(sock, buf, sizeof(buf)-1, 0, (struct sockaddr*)&raddr, &len);
        if (n>0) {
            buf[n]=0;
            // expected format: "rssi:-80,loss:0.02,jitter:12.3,rtt:200,throughput:1200"
            struct radio_metrics m = {0};
            m.rssi = -999; m.loss=0; m.jitter=0; m.rtt=0; m.throughput=0;
            char *p = strtok(buf, ",");
            while (p) {
                if (sscanf(p, "rssi:%d", &m.rssi)==1) {}
                if (sscanf(p, "loss:%lf", &m.loss)==1) {}
                if (sscanf(p, "jitter:%lf", &m.jitter)==1) {}
                if (sscanf(p, "rtt:%lf", &m.rtt)==1) {}
                if (sscanf(p, "throughput:%lf", &m.throughput)==1) {}
                p = strtok(NULL, ",");
            }
            update_metrics(&m);
            // log
            printf("[metrics] rssi=%d loss=%.3f rtt=%.1f jitter=%.1f\n", m.rssi, m.loss, m.rtt, m.jitter);
            fflush(stdout);
        }
    }
    close(sock);
    return NULL;
}

int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags==-1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void *connector_thread(void *arg) {
    int client_fd = *(int*)arg;
    free(arg);
    // connect to backend
    int backend_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in baddr;
    baddr.sin_family = AF_INET;
    baddr.sin_addr.s_addr = inet_addr(BACKEND_HOST);
    baddr.sin_port = htons(BACKEND_PORT);
    if (connect(backend_fd, (struct sockaddr*)&baddr, sizeof(baddr))<0) {
        perror("connect backend");
        close(client_fd);
        return NULL;
    }
    // set nonblocking
    set_nonblocking(client_fd);
    set_nonblocking(backend_fd);

    // use simple forward loop
    char buf[4096];
    while (running) {
        fd_set rset;
        int maxfd = (client_fd>backend_fd?client_fd:backend_fd)+1;
        FD_ZERO(&rset);
        FD_SET(client_fd, &rset);
        FD_SET(backend_fd, &rset);
        struct timeval tv = {1,0};
        int rv = select(maxfd, &rset, NULL, NULL, &tv);
        if (rv<0) break;
        if (FD_ISSET(client_fd, &rset)) {
            int n = recv(client_fd, buf, sizeof(buf), 0);
            if (n<=0) break;
            // TODO: classification by header/port to set priority; placeholder: if first byte==0x01 -> critical
            int critical = (buf[0]==1);
            // evaluate decisions
            struct decisions d = evaluate_decisions();
            if (d.adjust_sndbuf) {
                setsockopt(backend_fd, SOL_SOCKET, SO_SNDBUF, &d.sndbuf, sizeof(d.sndbuf));
            }
            // compression / encryption decisions would be applied here (placeholder)
            int wn = send(backend_fd, buf, n, 0);
            (void)wn;
        }
        if (FD_ISSET(backend_fd, &rset)) {
            int n = recv(backend_fd, buf, sizeof(buf), 0);
            if (n<=0) break;
            int wn = send(client_fd, buf, n, 0);
            (void)wn;
        }
    }
    close(client_fd);
    close(backend_fd);
    return NULL;
}

int main(int argc, char **argv) {
    signal(SIGINT, sigint_handler);
    // start metrics receiver
    pthread_t mth;
    pthread_create(&mth, NULL, metrics_receiver, NULL);

    // start metrics exporter endpoint
    pthread_t exp;
    metrics_start(metrics_listen_port);

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    int reuse = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    struct sockaddr_in laddr;
    laddr.sin_family = AF_INET;
    laddr.sin_addr.s_addr = inet_addr(DEFAULT_LISTEN);
    laddr.sin_port = htons(DEFAULT_PORT);
    if (bind(listen_fd, (struct sockaddr*)&laddr, sizeof(laddr))<0) {
        perror("bind");
        return 1;
    }
    listen(listen_fd, 10);
    printf("Proxy listening on %s:%d -> backend %s:%d\n", DEFAULT_LISTEN, DEFAULT_PORT, BACKEND_HOST, BACKEND_PORT);
    fflush(stdout);

    while (running) {
        int c = accept(listen_fd, NULL, NULL);
        if (c<0) { usleep(100000); continue; }
        int *pfd = malloc(sizeof(int));
        *pfd = c;
        pthread_t th;
        pthread_create(&th, NULL, connector_thread, pfd);
    }
    close(listen_fd);
    return 0;
}
