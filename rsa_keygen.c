#include <stdio.h>
#include <stdlib.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

//generate RSA key pair and save files
int generate_rsa_keypair(int bits, const char* priv_key_file, const char* pub_key_file) {
    RSA *rsa = NULL;
    BIGNUM *bne = NULL;
    BIO *bp_private = NULL, *bp_public = NULL;
    int ret = 0;
    unsigned long e = RSA_F4;

    //generate RSA key structure
    bne = BN_new();
    if (!BN_set_word(bne, e)) {
        fprintf(stderr, "Error setting public exponent.\n");
        goto free_all;
    }

    rsa = RSA_new();
    if (!RSA_generate_key_ex(rsa, bits, bne, NULL)) {
        fprintf(stderr, "Error generating RSA key.\n");
        ERR_print_errors_fp(stderr);
        goto free_all;
    }

    //save private key to file (PEM format)
    bp_private = BIO_new_file(priv_key_file, "w+");
    if(!bp_private) {
        fprintf(stderr, "Error creating private key file BIO.\n");
        goto free_all;
    }

    if (!PEM_write_bio_RSAPrivateKey(bp_private,rsa, NULL, NULL, 0, NULL, NULL)) {
        fprintf(stderr, "Error writing private key to BIO.\n");
        goto free_all;
    }

    //save public key to file (PEM format)
    bp_public = BIO_new_file(pub_key_file, "w+");
    if(!bp_public) {
        fprintf(stderr, "Error creating public key file BIO.\n");
        goto free_all;
    }

    //use PEM_write_bio_RSA_PUBKEY for standard public key format
    if (!PEM_write_bio_RSA_PUBKEY(bp_public, rsa)) {
        fprintf(stderr, "Error writing public key to BIO.\n");
        ERR_print_errors_fp(stderr);
        goto free_all;
    }

    printf("RSA key pair generated successfully (%d bits).\n", bits);
    printf("Private key saved to: %s\n", priv_key_file);
    printf("Public key saved to: %s\n", pub_key_file);
    ret =1;     //success

free_all:
    BIO_free_all(bp_public);
    BIO_free_all(bp_private);
    RSA_free(rsa);
    BN_free(bne);

    return ret;
}

/*int main() {
    int key_bits = 2048;
    const char* private_key_filename = "private_key.pem";
    const char* public_key_filename = "public_key.pem";

    //init error strings
    ERR_load_crypto_strings();
    OpenSSL_add_all_algorithms();

    if (!generate_rsa_keypair(key_bits, private_key_filename, public_key_filename)) {
        fprintf(stderr, "Key generation failed.\n");
        return EXIT_FAILURE;
    }

    //cleanup
    EVP_cleanup();
    ERR_free_strings();

    return EXIT_SUCCESS;
}*/