/*
 * TLS adapter - placeholder
 *
 * This file contains stubs that select cipher preferences and setup TLS contexts.
 * For demo mode this is non-functional. In production, implement using OpenSSL or mbedTLS.
 *
 * TODO: implement full OpenSSL initialization, certificate loading, mTLS, and dynamic cipher selection.
 */

#include <stdio.h>
#include "adapter_tls.h"

int tls_init() {
    // TODO: call OpenSSL initialization here
    // e.g., SSL_library_init(); OpenSSL_add_all_algorithms(); SSL_load_error_strings();
    return 0;
}

int tls_choose_cipher_by_quality(int cipher_pref) {
    // Return a cipher id/enum to be used when establishing TLS
    if (cipher_pref == 2) {
        // prefer ChaCha20-Poly1305
        return 2;
    }
    return 1; // AES-GCM
}
