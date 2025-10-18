/*
 * Minimal Prometheus-style metrics exporter (very small)
 * Exposes /metrics and /health on port 9100 (configurable)
 *
 * TODO: restrict access, add auth, and integrate proper prometheus client library in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

static int metrics_listen_port = 9100;
static int running = 1;

/* sample metrics - in a real implementation these are updated atomically by proxy logic */
static double g_rtt = 0.0;
static double g_pdr = 1.0;
static int g_queue_len = 0;
static pthread_mutex_t mlock = PTHREAD_MUTEX_INITIALIZER;

void metrics_set_rtt(double v) { pthread_mutex_lock(&mlock); g_rtt = v; pthread_mutex_unlock(&mlock); }
void metrics_set_pdr(double v) { pthread_mutex_lock(&mlock); g_pdr = v; pthread_mutex_unlock(&mlock); }
void metrics_set_queue(int v) { pthread_mutex_lock(&mlock); g_queue_len = v; pthread_mutex_unlock(&mlock); }

static void *metrics_thread(void *arg) {
    int port = metrics_listen_port;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr))<0) {
        perror("metrics bind");
        return NULL;
    }
    listen(sock, 5);
    while (running) {
        int c = accept(sock, NULL, NULL);
        if (c<0) continue;
        char buf[2048];
        int n = recv(c, buf, sizeof(buf)-1, 0);
        if (n>0) {
            buf[n]=0;
            if (strstr(buf, "GET /metrics")!=NULL) {
                char out[1024];
                pthread_mutex_lock(&mlock);
                double rtt = g_rtt;
                double pdr = g_pdr;
                int q = g_queue_len;
                pthread_mutex_unlock(&mlock);
                int len = snprintf(out, sizeof(out),
                    "# HELP proxy_rtt_ms Estimated RTT ms\nproxy_rtt_ms %f\n# HELP proxy_pdr Packet delivery rate\nproxy_pdr %f\n# HELP proxy_queue_len Queue length\nproxy_queue_len %d\n",
                    rtt, pdr, q);
                char header[256];
                snprintf(header, sizeof(header), "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nContent-Length: %d\r\n\r\n", len);
                send(c, header, strlen(header), 0);
                send(c, out, len, 0);
            } else if (strstr(buf, "GET /health")!=NULL) {
                const char *h = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 2\r\n\r\nOK";
                send(c, h, strlen(h), 0);
            } else {
                const char *h = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
                send(c, h, strlen(h), 0);
            }
        }
        close(c);
    }
    close(sock);
    return NULL;
}

void metrics_start(int port) {
    metrics_listen_port = port;
    pthread_t th;
    pthread_create(&th, NULL, metrics_thread, NULL);
}

/* small API to update metrics from proxy */
void metrics_update_from_probe(double rtt, double pdr, int qlen) {
    metrics_set_rtt(rtt);
    metrics_set_pdr(pdr);
    metrics_set_queue(qlen);
}
