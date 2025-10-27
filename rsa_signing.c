#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/sha.h>
#include <openssl/err.h>

//function to sign a message hash using private key
//returns allocated signature buffer, caller must free
//set sig_len to the length of signature
unsigned char* rsa_sign_hash(const char* priv_key_file,
                            const unsigned char* message_hash,
                            size_t hash_len,
                            unsigned int* sig_len)
{
    RSA *rsa = NULL;
    FILE *fp = NULL;
    unsigned char *sig = NULL;
    int ret = 0;

    //read private key from file
    fp = fopen(priv_key_file, "rb");
    if (!fp) {
        perror("Error opening private key file");
        return NULL;
    }

    rsa = PEM_read_RSAPrivateKey(fp, NULL, NULL, NULL);
    fclose(fp);
    if (!rsa) {
        fprintf(stderr, "Error reading private key.\n");
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    //allocate buffer for signature
    //RSA_size gives maximum possible signature length
    sig = (unsigned char*)malloc(RSA_size(rsa));
    if (!sig) {
        fprintf(stderr, "Error allocating memory for signature.\n");
        RSA_free(rsa);
        return NULL;
    }

    //sign hash (using PKCS#1 v1.5 padding, common for signatures)
    //NID_sha256 indicates the hash algorithm used
    ret = RSA_sign(NID_sha256, message_hash, hash_len, sig, sig_len, rsa);
    RSA_free(rsa);

    if (ret != 1) {
        fprintf(stderr, "Error creating RSA signature.\n");
        ERR_print_errors_fp(stderr);
        free(sig);
        return NULL;
    }

    printf ("Signature created successfully.\n");
    return sig;
}

/*int main () {
    const char* message = "This is the message to be signed.";
    const char* private_key_filename = "private_key.pem";
    unsigned char hash[SHA256_DIGEST_LENGTH];
    unsigned char* signature = NULL;
    unsigned int signature_len = 0;

    //initialize openssl
    ERR_load_crypto_strings();
    OpenSSL_add_all_algorithms();

    //calculate hash of message
    if (!SHA256((unsigned char*)message, strlen(message), hash)) {
        fprintf(stderr, "Error calculating SHA256 hash.\n");
        EVP_cleanup();
        ERR_free_strings();
        return EXIT_FAILURE;
    }
    printf("Message hash calculated.\n");

    //sign the hash
    signature = rsa_sign_hash(private_key_filename, hash, SHA256_DIGEST_LENGTH, &signature_len);

    if (!signature) {
        fprintf(stderr, "Signing failed.\n");
        EVP_cleanup();
        ERR_free_strings();
        return EXIT_FAILURE;
    }

    printf("Signature length: %u bytes\n", signature_len);
    //in normal application, we would now transmit/store signature

    //cleanup
    free(signature);
    EVP_cleanup();
    ERR_free_strings();

    return EXIT_SUCCESS;
}*/