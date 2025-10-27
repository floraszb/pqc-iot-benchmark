#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"

/*int main() {
    unsigned char pk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_PUBLICKEYBYTES];
    unsigned char sk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_SECRETKEYBYTES];
    unsigned char *sm = NULL;
    unsigned char *m = (unsigned char *)"This message is to be signed";
    size_t mlen = strlen((const char*)m);
    size_t smlen;
    int ret_val;

    printf("Generating a dummy key pair to get a secret key...\n");
    if (PQCLEAN_MLDSA65_CLEAN_crypto_sign_keypair(pk, sk) != 0) {
        fprintf(stderr, "Dummy key generation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Using generated secret key for signing demo.\n");

    printf("\nSigning message with Dilithium-%s...\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_ALGNAME);
    printf("Message length: %zu bytes\n", mlen);
    printf("Signature size: %d bytes\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_BYTES);

    sm = (unsigned char*)malloc(PQCLEAN_MLDSA65_CLEAN_CRYPTO_BYTES + mlen);
    if (!sm) {
        fprintf(stderr, "Failed to allocate memory for signed message.\n");
        return EXIT_FAILURE;
    }

    ret_val = PQCLEAN_MLDSA65_CLEAN_crypto_sign(sm, &smlen, m, mlen, sk);

    if (ret_val != 0) {
        fprintf(stderr, "Dilithium signing failed! Error code: %d\n", ret_val);
        free(sm);
        return EXIT_FAILURE;
    }

    printf("Dilithium signing was successful!\n");
    printf("Signed message length (sig + msg): %zu bytes\n", smlen);

    printf("Signed message (first 8 bytes of signature part): ");
    for (int i = 0; i < 8; i++) printf("%02X ", sm[i]);
    printf("\n");

    free(sm);
    return EXIT_SUCCESS;
}*/