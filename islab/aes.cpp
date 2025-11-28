#include <stdio.h>
#include <string.h>

#define BLOCK_SIZE 16  // AES block size is 128 bits = 16 bytes

// Substitution box (S-box) and its inverse
unsigned char sbox[256];
unsigned char inv_sbox[256];

// Initialize S-box and Inverse S-box
void initializeSBoxes() {
    for (int i = 0; i < 256; i++) {
        sbox[i] = (i + 1) % 256;         // Just a simple substitution: next byte
        inv_sbox[sbox[i]] = i;           // Reverse mapping
    }
}

// AES-like encryption: Substitute + XOR
void aesEncrypt(const char *plaintext, const char *key, char *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        unsigned char p = (unsigned char)plaintext[i];
        unsigned char k = (unsigned char)key[i];
        ciphertext[i] = sbox[p] ^ k;
    }
}

// AES-like decryption: XOR + Inverse Substitute
void aesDecrypt(const char *ciphertext, const char *key, char *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        unsigned char c = (unsigned char)ciphertext[i];
        unsigned char k = (unsigned char)key[i];
        plaintext[i] = inv_sbox[c ^ k];
    }
}

int main() {
    char plaintext[BLOCK_SIZE + 1] = {0};
    char key[BLOCK_SIZE + 1] = {0};
    char ciphertext[BLOCK_SIZE];
    char decrypted[BLOCK_SIZE + 1] = {0};

    initializeSBoxes();

    printf("Enter 16-character plaintext: ");
    scanf("%16s", plaintext);

    printf("Enter 16-character key: ");
    scanf("%16s", key);

    aesEncrypt(plaintext, key, ciphertext);

    printf("Encrypted (hex): ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", (unsigned char)ciphertext[i]);
    }
    printf("\n");

    aesDecrypt(ciphertext, key, decrypted);
    decrypted[BLOCK_SIZE] = '\0'; // Null-terminate

    printf("Decrypted text: %s\n", decrypted);

    return 0;
}

