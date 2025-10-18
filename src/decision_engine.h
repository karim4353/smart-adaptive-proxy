#ifndef DECISION_ENGINE_H
#define DECISION_ENGINE_H

struct radio_metrics {
    int rssi; /* dBm */
    double loss; /* 0..1 */
    double jitter; /* ms */
    double rtt; /* ms */
    double throughput; /* kbps */
};

enum cipher_pref { CIPHER_AES_GCM = 1, CIPHER_CHACHA20 = 2 };

struct decisions {
    int use_compression;
    int preferred_cipher;
    int increase_retransmit;
    int adjust_sndbuf;
    int sndbuf;
};

void update_metrics(struct radio_metrics *m);
struct decisions evaluate_decisions();
struct radio_metrics get_metrics_snapshot();

#endif
