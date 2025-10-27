#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"

/*int main() {
    unsigned char pk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_PUBLICKEYBYTES];
    unsigned char ct[PQCLEAN_MLKEM768_CLEAN_CRYPTO_CIPHERTEXTBYTES];
    unsigned char ss[PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES];
    int ret_val;

    //load or generate public key
    //in real scenario pk would be recieved from the other party
    //here we generate one just to get a pk
    unsigned char temp_sk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_SECRETKEYBYTES];
    if (PQCLEAN_MLKEM768_CLEAN_crypto_kem_keypair(pk, temp_sk) != 0) {
        fprintf(stderr, "Dummy key generation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Using generated public key for encapsulation demo.\n");
    printf("Public key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", pk[i]);
    printf("\n");

    printf("\nPerforming Kyber-%s encapsulation...\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_ALGNAME);
    printf("Ciphertext size: %d bytes\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_CIPHERTEXTBYTES);
    printf("Shared secret size: %d bytes\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_BYTES);

    //call encapsulation function
    ret_val = PQCLEAN_MLKEM768_CLEAN_crypto_kem_enc(ct, ss, pk);

    if (ret_val != 0) {
        fprintf(stderr, "Kyber encapsulation failed! Error code: %d\n", ret_val);
        return EXIT_FAILURE;
    }

    printf("Kyber encapsulation successful.\n");

    //ct would be sent to the party holding the private key
    //ss is kept by this party
    printf("Ciphertext (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", ct[i]);
    printf("\n");

    printf("Shared secret (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", ss[i]);
    printf("\n");

    //normally code would continue, to load pk to a file, and save ct to a file

    return EXIT_SUCCESS;
}*/