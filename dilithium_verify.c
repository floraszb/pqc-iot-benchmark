#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"

/*int main() {
    unsigned char pk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_PUBLICKEYBYTES];
    unsigned char sk[PQCLEAN_MLDSA65_CLEAN_CRYPTO_SECRETKEYBYTES];
    unsigned char *sm = NULL;
    unsigned char *m_original = (unsigned char *)"This message is to be signed";
    size_t mlen_original = strlen((const char*)m_original);
    size_t smlen;
    unsigned char *m_extracted = NULL;
    size_t mlen_extracted;
    int ret_val;

    printf("Generating a dummy key pair and signing message to get test data...\n");
    if (PQCLEAN_MLDSA65_CLEAN_crypto_sign_keypair(pk, sk) != 0) {
        fprintf(stderr, "Dummy key generation failed.\n");
        return EXIT_FAILURE;
    }

    sm = (unsigned char*)malloc(PQCLEAN_MLDSA65_CLEAN_CRYPTO_BYTES + mlen_original);
    if (!sm) { 
        fprintf(stderr,"Malloc failed.\n");
        return EXIT_FAILURE; 
    }
    if (PQCLEAN_MLDSA65_CLEAN_crypto_sign(sm, &smlen, m_original, mlen_original, sk) != 0) {
         fprintf(stderr, "Dummy signing failed.\n");
         free(sm);
         return EXIT_FAILURE;
    }

    printf("Using generated public key and signed message blob for verification demo.\n");
    printf("\nVerifying signed message with Dilithium-%s...\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_ALGNAME);
    printf("Public key size: %d bytes\n", PQCLEAN_MLDSA65_CLEAN_CRYPTO_PUBLICKEYBYTES);
    printf("Signed message blob length: %zu bytes\n", smlen);

    m_extracted = (unsigned char *)malloc(smlen);
     if (!m_extracted) {
        fprintf(stderr, "Failed to allocate memory for extracted message.\n");
        free(sm);
        return EXIT_FAILURE;
    }

    ret_val = PQCLEAN_MLDSA65_CLEAN_crypto_sign_open(m_extracted, &mlen_extracted, sm, smlen, pk);

    if (ret_val != 0) {
        //verification failure means the signature is invalid/tampered
        //the contents of m_extracted should be discarded
        fprintf(stderr, "Dilithium verification failed! Error code: %d. Signature is invalid.\n", ret_val);
        free(m_extracted);
        free(sm); // Free the demo sm
        return EXIT_FAILURE;
    }

    printf("Dilithium verification successful!\n");
    printf("Extracted message length: %zu bytes\n", mlen_extracted);

    //m_extracted now contains the original message if verification passed
    printf("Extracted Message (first %zu bytes): %.*s\n",
           (mlen_extracted > 32 ? 32 : mlen_extracted),
           (int)mlen_extracted, m_extracted);

    if (mlen_original == mlen_extracted && memcmp(m_original, m_extracted, mlen_original) == 0) {
        printf("SUCCESS: Extracted message matches the original!\n");
    }
    else {
        printf("FAILURE: Extracted message DOES NOT match the original!\n");
        free(m_extracted);
        free(sm);
        return EXIT_FAILURE;
    }

    free(m_extracted);
    free(sm);
    
    return EXIT_SUCCESS;
}*/