#ifndef ADAPTER_TLS_H
#define ADAPTER_TLS_H
int tls_init();
int tls_choose_cipher_by_quality(int cipher_pref);
#endif
