#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//placefolder defines (replace with actual includes/values later)
#define RSA_PUBKEYBYTES 270
#define RSA_PRIVKEYBYTES 1200
#define RSA_SIGNATUREBYTES 256

//kyber768 sizes
#define KYBER_ALGNAME "ML-KEM-768"
#define KYBER_PUBKEYBYTES 1184
#define KYBER_SECKEYBYTES 2400
#define KYBER_CIPHERTEXTBYTES 1088
#define KYBER_SHAREDSECRETBYTES 32

//Dilithium3 sizes
#define DILITHIUM_ALGNAME "ML-DSA-65"
#define DILITHIUM_PUBKEYBYTES 1952
#define DILITHIUM_SECKEYBYTES 4032
#define DILITHIUM_SIGNATUREBYTES 3309

//RSA placeholders
int rsa_generate_keypair(int bits, unsigned char* pk_buf, unsigned char* sk_buf); // Modified to use buffers
int rsa_sign(const unsigned char* sk_buf, const unsigned char* msg, size_t msg_len, unsigned char* sig_buf, size_t* sig_len);
int rsa_verify(const unsigned char* pk_buf, const unsigned char* msg, size_t msg_len, const unsigned char* sig_buf, size_t sig_len);

//Kyber placeholders
int PQCLEAN_MLKEM768_CLEAN_crypto_kem_keypair(unsigned char *pk, unsigned char *sk);
int PQCLEAN_MLKEM768_CLEAN_crypto_kem_enc(unsigned char *ct, unsigned char *ss, const unsigned char *pk);
int PQCLEAN_MLKEM768_CLEAN_crypto_kem_dec(unsigned char *ss, const unsigned char *ct, const unsigned char *sk);

//Dilithium placeholders
int PQCLEAN_MLDSA65_CLEAN_crypto_sign_keypair(unsigned char *pk, unsigned char *sk);
int PQCLEAN_MLDSA65_CLEAN_crypto_sign(unsigned char *sm, size_t *smlen, const unsigned char *m, size_t mlen, const unsigned char *sk);
int PQCLEAN_MLDSA65_CLEAN_crypto_sign_open(unsigned char *m, size_t *mlen, const unsigned char *sm, size_t smlen, const unsigned char *pk);

//returning time difference in miliseconds
double time_diff_ms(clock_t start, clock_t end) {
    return ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;
}

int main(){
    clock_t start_time, end_time;
    double duration_ms;
    const int NUM_ITERATIONS = 100;
    int i;

    //allocate memory for keys and outputs
    //using fixed sizes here based on defines (in real code, handle errors)
    unsigned char rsa_pk[RSA_PUBKEYBYTES];
    unsigned char rsa_sk[RSA_PRIVKEYBYTES];
    unsigned char rsa_sig[RSA_SIGNATUREBYTES];
    size_t rsa_sig_len;

    unsigned char kyber_pk[KYBER_PUBKEYBYTES];
    unsigned char kyber_sk[KYBER_SECKEYBYTES];
    unsigned char kyber_ct[KYBER_CIPHERTEXTBYTES];
    unsigned char kyber_ss_enc[KYBER_SHAREDSECRETBYTES];
    unsigned char kyber_ss_dec[KYBER_SHAREDSECRETBYTES];

    unsigned char dilithium_pk[DILITHIUM_PUBKEYBYTES];
    unsigned char dilithium_sk[DILITHIUM_SECKEYBYTES];
    unsigned char *dilithium_sm = NULL;
    size_t dilithium_smlen;
    unsigned char *dilithium_m_out = NULL;
    size_t dilithium_mlen_out;

    const unsigned char *message = (unsigned char *)"This is a sample message for benchmarking.";
    size_t message_len = strlen((const char*)message);

    printf("Starting Benchmarks (Iterations: %d)\n", NUM_ITERATIONS);
    printf("=======================================\n");

    //generate keys first 
    printf("Generating keys...\n");
    if (rsa_generate_keypair(2048, rsa_pk, rsa_sk) != 1) { fprintf(stderr, "RSA keygen stub failed?\n");}
    if (PQCLEAN_MLKEM768_CLEAN_crypto_kem_keypair(kyber_pk, kyber_sk) != 0) { fprintf(stderr, "Kyber keygen failed.\n"); }
    if (PQCLEAN_MLDSA65_CLEAN_crypto_sign_keypair(dilithium_pk, dilithium_sk) != 0) { fprintf(stderr, "Dilithium keygen failed.\n"); }
    printf("Keys generated.\n");
    printf("---------------------------------------\n");

    //RSA benchmark
    printf("Benchmarking RSA-2048 Sign...\n");
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        rsa_sign(rsa_sk, message, message_len, rsa_sig, &rsa_sig_len);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("RSA Sign Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);

    printf("Benchmarking RSA-2048 Verify...\n");
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        rsa_verify(rsa_pk, message, message_len, rsa_sig, rsa_sig_len);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("RSA Verify Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);
    printf("---------------------------------------\n");

    //Kyber benchark
    printf("Benchmarking Kyber-%s Encapsulation...\n", "Kyber768"); // Replace with CRYPTO_ALGNAME if available
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        PQCLEAN_MLKEM768_CLEAN_crypto_kem_enc(kyber_ct, kyber_ss_enc, kyber_pk);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("Kyber Encaps Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);

    printf("Benchmarking Kyber-%s Decapsulation...\n", "Kyber768");
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        PQCLEAN_MLKEM768_CLEAN_crypto_kem_dec(kyber_ss_dec, kyber_ct, kyber_sk);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("Kyber Decaps Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);
    printf("---------------------------------------\n");

    //dilithium benchmark
    dilithium_sm = (unsigned char *)malloc(DILITHIUM_SIGNATUREBYTES + message_len);
    if (!dilithium_sm) { fprintf(stderr, "Malloc failed for dilithium_sm\n"); return EXIT_FAILURE; }
    dilithium_m_out = (unsigned char *)malloc(DILITHIUM_SIGNATUREBYTES + message_len);
    if (!dilithium_m_out) { fprintf(stderr, "Malloc failed for dilithium_m_out\n"); free(dilithium_sm); return EXIT_FAILURE; }


    printf("Benchmarking Dilithium-%s Sign...\n", "Dilithium3"); // Replace with CRYPTO_ALGNAME
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        PQCLEAN_MLDSA65_CLEAN_crypto_sign(dilithium_sm, &dilithium_smlen, message, message_len, dilithium_sk);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("Dilithium Sign Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);


    printf("Benchmarking Dilithium-%s Verify...\n", "Dilithium3");
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; ++i) {
        PQCLEAN_MLDSA65_CLEAN_crypto_sign_open(dilithium_m_out, &dilithium_mlen_out, dilithium_sm, dilithium_smlen, dilithium_pk);
    }
    end_time = clock();
    duration_ms = time_diff_ms(start_time, end_time);
    printf("Dilithium Verify Avg Time: %.4f ms\n", duration_ms / NUM_ITERATIONS);
    printf("---------------------------------------\n");

    //cleanup
    free(dilithium_sm);
    free(dilithium_m_out);

    printf("\nBenchmarks finished.\n");

    return EXIT_SUCCESS;

}

int rsa_generate_keypair(int bits, unsigned char* pk_buf, unsigned char* sk_buf) {
    printf("STUB: RSA Keygen (%d bits)\n", bits);
    return 1;
}
int rsa_sign(const unsigned char* sk_buf, const unsigned char* msg, size_t msg_len, unsigned char* sig_buf, size_t* sig_len) {
    *sig_len = RSA_SIGNATUREBYTES;
    return 1;
}
int rsa_verify(const unsigned char* pk_buf, const unsigned char* msg, size_t msg_len, const unsigned char* sig_buf, size_t sig_len) {
    return 1;
}