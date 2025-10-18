/*
 * Simple rule-based decision engine.
 * Receives radio metrics and exposes a small API to query actions.
 *
 * TODO: hook for lightweight ML model or external scorer.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "decision_engine.h"

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static struct radio_metrics current = { .rssi = -999, .loss = 0.0, .jitter = 0.0 };

void update_metrics(struct radio_metrics *m) {
    pthread_mutex_lock(&lock);
    current = *m;
    pthread_mutex_unlock(&lock);
}

struct decisions evaluate_decisions() {
    struct decisions d = {0};
    pthread_mutex_lock(&lock);
    struct radio_metrics m = current;
    pthread_mutex_unlock(&lock);

    // simple heuristics
    if (m.rssi < -85 || m.loss > 0.10) {
        d.use_compression = 0; // disable compression for critical reliability
        d.preferred_cipher = CIPHER_AES_GCM;
        d.increase_retransmit = 1;
        d.adjust_sndbuf = 1;
        d.sndbuf = 64*1024;
    } else if (m.rssi < -70 || m.loss > 0.03) {
        d.use_compression = 1;
        d.preferred_cipher = CIPHER_CHACHA20;
        d.increase_retransmit = 0;
        d.adjust_sndbuf = 1;
        d.sndbuf = 32*1024;
    } else {
        d.use_compression = 1;
        d.preferred_cipher = CIPHER_AES_GCM;
        d.increase_retransmit = 0;
        d.adjust_sndbuf = 0;
        d.sndbuf = 128*1024;
    }
    return d;
}

/* For unit tests */
struct radio_metrics get_metrics_snapshot() {
    pthread_mutex_lock(&lock);
    struct radio_metrics s = current;
    pthread_mutex_unlock(&lock);
    return s;
}
