#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BLOCK_SIZE 8 // DES works on 64-bit blocks (8 bytes)

// Function prototypes
void desEncrypt(const char *plaintext, const char *key, char *ciphertext);
void desDecrypt(const char *ciphertext, const char *key, char *plaintext);
void xorOperation(const char *input, const char *key, char *output);

int main() {
    char plaintext[BLOCK_SIZE + 1];  // Input text (8 characters + null terminator)
    char key[BLOCK_SIZE + 1];       // Key (8 characters + null terminator)
    char ciphertext[BLOCK_SIZE + 1];
    char decryptedtext[BLOCK_SIZE + 1];

    printf("Enter plaintext (8 characters): ");
    scanf("%8s", plaintext);

    printf("Enter key (8 characters): ");
    scanf("%8s", key);

    // Encrypt the plaintext
    desEncrypt(plaintext, key, ciphertext);
    ciphertext[BLOCK_SIZE] = '\0';  // Null-terminate the ciphertext
    printf("Encrypted text: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", (unsigned char)ciphertext[i]); // Print as hexadecimal
    }
    printf("\n");

    // Decrypt the ciphertext
    desDecrypt(ciphertext, key, decryptedtext);
    decryptedtext[BLOCK_SIZE] = '\0';  // Null-terminate the decrypted text
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}

// Simplified DES encryption function
void desEncrypt(const char *plaintext, const char *key, char *ciphertext) {
    xorOperation(plaintext, key, ciphertext); // XOR operation as a basic example
}

// Simplified DES decryption function
void desDecrypt(const char *ciphertext, const char *key, char *plaintext) {
    xorOperation(ciphertext, key, plaintext); // XOR operation reverses encryption
}

// XOR operation for encryption/decryption (simplified example)
void xorOperation(const char *input, const char *key, char *output) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i]; // XOR each byte of input with the key
    }
}

