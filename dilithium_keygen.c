#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h" //dilithium api header

/*int main() {
    unsigned char pk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_PUBLICKEYBYTES];
    unsigned char sk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_SECRETKEYBYTES];
    int ret_val;

    printf("Generating Dilithium-%s key pair...\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_ALGNAME);
    printf("Public key size: %d bytes\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_PUBLICKEYBYTES);
    printf("Secret key size: %d bytes\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_SECRETKEYBYTES);

    ret_val = PQCLEAN_MLDSA65_CLEAN_crypto_sign_keypair(pk, sk);

    if (ret_val != 0) {
        fprintf(stderr, "Dilithium key generation failed! Error code: %d\n", ret_val);
        return EXIT_FAILURE;
    }
    printf("Dilithium key pair generated successfully.\n");

    printf("Public Key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", pk[i]);
    printf("\n");

    printf("Private Key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", sk[i]);
    printf("\n");

    return EXIT_SUCCESS;
}*/