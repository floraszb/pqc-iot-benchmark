#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"

/*int main() {
    unsigned char sk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_SECRETKEYBYTES];
    unsigned char ct[PQCLEAN_MLKEM768_CLEAN_CRYPTO_CIPHERTEXTBYTES];
    unsigned char ss_local[PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES];
    unsigned char ss_original[PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES];
    unsigned char pk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_PUBLICKEYBYTES];
    int ret_val;

    //generate and encapsulate keypair
    printf("Generating a key pair and encapsulating to get data...\n");
    if (PQCLEAN_MLKEM768_CLEAN_crypto_kem_keypair(pk, sk) != 0) {
        fprintf(stderr, "Dummy key generation failed.\n");
        return EXIT_FAILURE;
    }

    if(PQCLEAN_MLKEM768_CLEAN_crypto_kem_enc(ct, ss_original, pk) != 0) {
        fprintf(stderr, "Dummy encapsulation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Using generated secret key, and received ciphertext for decapsulation demo.\n");
    printf("Secret key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", sk[i]);
    printf("\n");

    printf("Ciphertext (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", ct[i]);
    printf("\n");

    printf("\nPerforming Kyber-%s decapsulation...\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_ALGNAME);
    printf("Shared secret size: %d bytes\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES);

    ret_val = PQCLEAN_MLKEM768_CLEAN_crypto_kem_dec(ss_local, ct, sk);

    if (ret_val != 0) {
        //decapsulation failure might indicate invalid ciphertext or potential attack. The derived ss_local should not be used
        fprintf(stderr, "Kyber decapsulation failed! Error code: %d. Ciphertext may be invalid.\n", ret_val);
        return EXIT_FAILURE;
    }

    printf("Kyber decapsulation successful.\n");

    //ss_local now sontains shared secret derived from ct and sk
    //it should match the ss generated during encapsulation
    printf("Derived shared secret (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", ss_local[i]);
    printf("\n");

    printf("Original shared secret (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", ss_original[i]);
    printf("\n");

    if (memcmp(ss_local, ss_original, PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES) == 0) {
        printf("SUCCESS: Derived shared secret matches the original!\n");
    }
    else {
        printf("FAILURE: Derived shared secret does not match the original.\n");
        return EXIT_FAILURE;
    }

    //can add code here to load sk and ct from files

    return EXIT_SUCCESS;
}*/