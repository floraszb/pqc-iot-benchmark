#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h" //include kyber API header from PQClean

/*int main() {
    unsigned char pk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_SECRETKEYBYTES];
    unsigned char sk[PQCLEAN_MLKEM768_CLEAN_CRYPTO_SECRETKEYBYTES];
    int ret_val;

    printf("Generating Kyber-%s key pair...\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_ALGNAME);
    printf("Public key size: %d bytes\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_PUBLICKEYBYTES);
    printf("Secret key size: %d bytes\n", PQCLEAN_MLKEM768_CLEAN_CRYPTO_SECRETKEYBYTES);

    //call key generation function
    ret_val = PQCLEAN_MLKEM768_CLEAN_crypto_kem_keypair(pk, sk);

    if (ret_val != 0) {
        fprintf(stderr, "Kyber key generation failed! Error code: %d\n", ret_val);
        return EXIT_FAILURE;
    }

    printf("Kyber key pair generated successfully!\n");

    //in a real application, we would now save/use pk and sk
    //for demonstration we'll just print a few bytes.
    printf("Public Key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", pk[i]);
    printf("\n");

    printf("Private Key (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02X ", sk[i]);
    printf("\n");

    //code can be added here, to save pk and sk to files if needed

    return EXIT_SUCCESS;
}*/