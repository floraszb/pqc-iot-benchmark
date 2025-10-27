#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/sha.h>
#include <openssl/err.h>

int rsa_verify_signature(const char* pub_key_file,
                        const unsigned char* message_hash,
                        size_t hash_len,
                        const unsigned char* signature,
                        unsigned int sig_len)
{
    RSA *rsa = NULL;
    FILE *fp = NULL;
    int ret = -1;

    //read public key from file
    fp = fopen(pub_key_file, "rb");
    if (!fp) {
        perror("Error opening public key file.");
        return -1;
    }

    //use PEM_read_RSA_PUBKEY for standard public key format
    rsa = PEM_read_RSA_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);
    if (!rsa) {
        fprintf(stderr, "Error reading public key.\n");
        ERR_print_errors_fp(stderr);
        return -1;
    }

    //verify the signature against the hash
    //NID_sha256 indicates the algorithm used for signing
    ret = RSA_verify(NID_sha256, message_hash, hash_len, signature, sig_len, rsa);
    RSA_free(rsa);

    if (ret != 1) {
        fprintf(stderr, "RSA signature verification failed.\n");
        ERR_print_errors_fp(stderr);
        return (ret == 0) ? 0 : -1;
    }

    printf("Signature verified successfully!\n");
    return 1;
}

//helper
//main needed for standalone testing
//in benchmark we get the signature from the signing step
//here we generate it  again for demonstration
unsigned char* rsa_sign_hash_for_verify(const char* priv_key_file,
                                        const unsigned char* message_hash,
                                        size_t hash_len,
                                        unsigned int* sig_len)
{
    RSA *rsa = NULL; FILE *fp =NULL; unsigned char *sig =NULL; int ret = 0;
    fp = fopen(priv_key_file, "rb"); if (!fp) return NULL;
    rsa = PEM_read_RSAPrivateKey(fp, NULL, NULL, NULL); fclose(fp); if (!rsa) return NULL;
    sig = (unsigned char*)malloc(RSA_size(rsa)); if (!sig) {RSA_free(rsa); return NULL; }
    ret = RSA_sign(NID_sha256, message_hash, hash_len, sig, sig_len, rsa);
    RSA_free(rsa); if (ret != 1) { free(sig); return NULL; } return sig;

}

/*int main() {
    const char* message = "This is the message to be signed.";
    const char* private_key_filename = "private_key.pem";
    const char* public_key_filename = "public_key.pem";
    unsigned char hash[SHA256_DIGEST_LENGTH];
    unsigned char* signature = NULL;
    unsigned int signature_len = 0;
    int verify_status;

    //initialize openssl
    ERR_load_crypto_strings();
    OpenSSL_add_all_algorithms();

    //calculate the hash of message (must match signing)
    if(!SHA256((unsigned char*)message, strlen(message), hash)) {
        fprintf(stderr, "Error calculating SHA256 hash.\n");
        return EXIT_FAILURE;
    }

    printf("Message hash calculated for verification.\n");

    //generate signature for testing
    //in general scenario you'd recieve this signature
    signature = rsa_sign_hash_for_verify(private_key_filename, hash, SHA256_DIGEST_LENGTH, &signature_len);
    if (!signature) {
        fprintf(stderr, "Failed to generate signature for verification test.\n");
        EVP_cleanup();
        ERR_free_strings();
        return EXIT_FAILURE;
    }

    printf("Test signature generated (length %u)\n", signature_len);
    //end test signature generation

    verify_status = rsa_verify_signature(public_key_filename, hash, SHA256_DIGEST_LENGTH, signature, signature_len);

    if (verify_status == 1) {
        printf("Verification successful!\n");
    }
    else if (verify_status == 0) {
        printf("Verification failed (signature does not match).\n");
    }
    else {
        printf("Verification process encountered an error.\n");
    }

    //cleanup
    free(signature);
    EVP_cleanup();
    ERR_free_strings();

    return (verify_status == 1) ? EXIT_SUCCESS : EXIT_FAILURE;
}*/