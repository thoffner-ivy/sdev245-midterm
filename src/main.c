#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <openssl/evp.h>
#include <openssl/rsa.h>

#define ALPHABET_SIZE 26
#define CAESAR_SHIFT_KEY 7
#define MESSAGE_LENGTH_MAX 64
#define RSA_KEY_BIT_COUNT 2048
#define RSA_KEY_BYTE_COUNT (RSA_KEY_BIT_COUNT / 8)

// `key` should be in the range [-ALPHABET_SIZE, ALPHABET_SIZE]
void caesar_shift(char *text, int key);
unsigned sha256_hash(const char *input, unsigned char *output);

int main(void) {
    char message[MESSAGE_LENGTH_MAX];
    int shift_key;

    fputs("Enter a message to be encrypted: ", stdout);

    fgets(message, sizeof message / sizeof *message, stdin);
    message[strcspn(message, "\n")] = '\0';

    fputs("Enter an amount to shift by: ", stdout);

    scanf("%d", &shift_key);

    // Flush input buffer
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    // Encrypt and decrypt the message with a caesar cipher

    caesar_shift(message, shift_key);

    printf("\nEncrypted message: %s\n", message);

    caesar_shift(message, -shift_key);

    printf("Decrypted message: %s\n", message);

    getchar();


    // Create a SHA256 hash for the message

    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned hash_length = sha256_hash(message, hash);

    fputs("Generated SHA256 hash: ", stdout);

    for (size_t i = 0; i < hash_length; ++i)
        printf("%02x", hash[i]);

    putchar('\n');

    getchar();

    // Create a signature for the hash

    RSA *rsa = RSA_new();
    BIGNUM *e = BN_new();
    BN_set_word(e, RSA_F4);

    if (RSA_generate_key_ex(rsa, RSA_KEY_BIT_COUNT, e, NULL) == 0) {
        fputs("Couldn't generate RSA key.\n", stderr);
        return EXIT_FAILURE;
    }

    BN_free(e);

    unsigned char signature[RSA_KEY_BYTE_COUNT];
    unsigned signature_length;

    if (RSA_sign(NID_sha256, hash, hash_length, signature, &signature_length, rsa) == 1) {
        puts("Hash was signed successfully.");
    } else {
        fputs("Failed to sign.\n", stderr);
        return EXIT_FAILURE;
    }

    fputs("Hash signature is: ", stdout);

    for (size_t i = 0; i < signature_length; ++i)
        printf("%02x", signature[i]);

    putchar('\n');
    
    getchar();

    // Verify the signature

    puts("Verifying signature of the hash...");
    if (RSA_verify(NID_sha256, hash, hash_length, signature, signature_length, rsa) == 1) {
        puts("Hash signature is valid.");
    } else {
        puts("Hash signature is invalid.");
    }
    
    return EXIT_SUCCESS;
}

void caesar_shift(char *text, int key) {
    // Ensure key is positive
    key += ALPHABET_SIZE;

    for (size_t i = 0; text[i] != '\0'; ++i) {
        // Don't encrypt non-alphabet characters
        if (!isalpha(text[i]))
            continue;
        
        const char base = islower(text[i]) ? 'a' : 'A';

        text[i] = (text[i] - base + key) % ALPHABET_SIZE + base;
    }
}

unsigned sha256_hash(const char *input, unsigned char *output) {
    EVP_MD_CTX *md_ctx = EVP_MD_CTX_new();
    const EVP_MD *md = EVP_sha256();
    unsigned length;

    EVP_DigestInit_ex(md_ctx, md, NULL);
    EVP_DigestUpdate(md_ctx, input, strlen(input));
    EVP_DigestFinal_ex(md_ctx, output, &length);

    EVP_MD_CTX_free(md_ctx);

    return length;
}
