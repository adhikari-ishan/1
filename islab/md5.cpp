#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

// Define the initial chaining variables for MD5
#define A0 0x67452301
#define B0 0xefcdab89
#define C0 0x98badcfe
#define D0 0x10325476

// Left rotation function
#define LEFTROTATE(x, c) (((x) << (c)) | ((x) >> (32 - (c))))

// MD5 basic functions (F, G, H, I)
#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))

// MD5 step operations
#define FF(a, b, c, d, x, s, ac) { \
    (a) += F((b), (c), (d)) + (x) + (uint32_t)(ac); \
    (a) = LEFTROTATE((a), (s)); \
    (a) += (b); \
}
#define GG(a, b, c, d, x, s, ac) { \
    (a) += G((b), (c), (d)) + (x) + (uint32_t)(ac); \
    (a) = LEFTROTATE((a), (s)); \
    (a) += (b); \
}
#define HH(a, b, c, d, x, s, ac) { \
    (a) += H((b), (c), (d)) + (x) + (uint32_t)(ac); \
    (a) = LEFTROTATE((a), (s)); \
    (a) += (b); \
}
#define II(a, b, c, d, x, s, ac) { \
    (a) += I((b), (c), (d)) + (x) + (uint32_t)(ac); \
    (a) = LEFTROTATE((a), (s)); \
    (a) += (b); \
}

// Padding function
unsigned char* md5_padding(const unsigned char* message, uint32_t length, uint32_t* padded_length) {
    uint32_t num_blocks = ((length + 8) / 64) + 1;
    *padded_length = num_blocks * 64;
    unsigned char* padded_message = (unsigned char*)malloc(*padded_length);
    if (!padded_message) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    memcpy(padded_message, message, length);

    // Append the '1' bit
    padded_message[length] = 0x80;

    // Append zeros until 56 bytes (448 bits)
    for (uint32_t i = length + 1; i < *padded_length - 8; ++i) {
        padded_message[i] = 0x00;
    }

    // Append the original message length in bits (little-endian)
    uint64_t bit_length = length * 8;
    for (int i = 0; i < 8; ++i) {
        padded_message[*padded_length - 8 + i] = (unsigned char)(bit_length >> (i * 8));
    }

    return padded_message;
}

// MD5 main transformation function
void md5_transform(uint32_t state[4], const uint32_t block[16]) {
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];

    // Round 1
    FF(a, b, c, d, block[ 0],  7, 0xd76aa478);
    FF(d, a, b, c, block[ 1], 12, 0xe8c7b756);
    FF(c, d, a, b, block[ 2], 17, 0x242070db);
    FF(b, c, d, a, block[ 3], 22, 0xc1bdceee);
    FF(a, b, c, d, block[ 4],  7, 0xf57c0faf);
    FF(d, a, b, c, block[ 5], 12, 0x4787c62a);
    FF(c, d, a, b, block[ 6], 17, 0xa8304613);
    FF(b, c, d, a, block[ 7], 22, 0xfd469501);
    FF(a, b, c, d, block[ 8],  7, 0x698098d8);
    FF(d, a, b, c, block[ 9], 12, 0x8b44f7af);
    FF(c, d, a, b, block[10], 17, 0xfffa3942);
    FF(b, c, d, a, block[11], 22, 0x8771f681);
    FF(a, b, c, d, block[12],  7, 0x6d9d6122);
    FF(d, a, b, c, block[13], 12, 0xfde5380c);
    FF(c, d, a, b, block[14], 17, 0xa4beea44);
    FF(b, c, d, a, block[15], 22, 0x4bdecfa9);

    // Round 2
    GG(a, b, c, d, block[ 1],  5, 0xf6bb4b60);
    GG(d, a, b, c, block[ 6],  9, 0xbebfbc70);
    GG(c, d, a, b, block[11], 14, 0x289b7ec6);
    GG(b, c, d, a, block[ 0], 20, 0xeaa127fa);
    GG(a, b, c, d, block[ 5],  5, 0xd4ef3085);
    GG(d, a, b, c, block[10],  9, 0x04881d05);
    GG(c, d, a, b, block[15], 14, 0xd9d4d039);
    GG(b, c, d, a, block[ 4], 20, 0xe6db99e5);
    GG(a, b, c, d, block[ 9],  5, 0x1fa27cf8);
    GG(d, a, b, c, block[14],  9, 0xc4ac5665);
    GG(c, d, a, b, block[ 3], 14, 0xf4292244);
    GG(b, c, d, a, block[ 8], 20, 0x432aff97);
    GG(a, b, c, d, block[13],  5, 0xab9423a7);
    GG(d, a, b, c, block[ 2],  9, 0xfc93a039);
    GG(c, d, a, b, block[ 7], 14, 0x655b59c3);
    GG(b, c, d, a, block[12], 20, 0x8f0ccc92);

    // Round 3
    HH(a, b, c, d, block[ 5],  4, 0xfffa3942);
    HH(d, a, b, c, block[ 8], 11, 0x8771f681);
    HH(c, d, a, b, block[11], 16, 0x6d9d6122);
    HH(b, c, d, a, block[14], 23, 0xfde5380c);
    HH(a, b, c, d, block[ 1],  4, 0xa4beea44);
    HH(d, a, b, c, block[ 4], 11, 0x4bdecfa9);
    HH(c, d, a, b, block[ 7], 16, 0xf6bb4b60);
    HH(b, c, d, a, block[10], 23, 0xbebfbc70);
    HH(a, b, c, d, block[13],  4, 0x289b7ec6);
    HH(d, a, b, c, block[ 0], 11, 0xeaa127fa);
    HH(c, d, a, b, block[ 3], 16, 0xd4ef3085);
    HH(b, c, d, a, block[ 6], 23, 0x04881d05);
    HH(a, b, c, d, block[ 9],  4, 0xd9d4d039);
    HH(d, a, b, c, block[12], 11, 0xe6db99e5);
    HH(c, d, a, b, block[15], 16, 0x1fa27cf8);
    HH(b, c, d, a, block[ 2], 23, 0xc4ac5665);

    // Round 4
    II(a, b, c, d, block[ 0],  6, 0xf4292244);
    II(d, a, b, c, block[ 7], 10, 0x432aff97);
    II(c, d, a, b, block[14], 15, 0xab9423a7);
    II(b, c, d, a, block[ 5], 21, 0xfc93a039);
    II(a, b, c, d, block[12],  6, 0x655b59c3);
    II(d, a, b, c, block[ 3], 10, 0x8f0ccc92);
    II(c, d, a, b, block[10], 15, 0xfffa3942);
    II(b, c, d, a, block[ 1], 21, 0x8771f681);
    II(a, b, c, d, block[ 8],  6, 0x6d9d6122);
    II(d, a, b, c, block[15], 10, 0xfde5380c);
    II(c, d, a, b, block[ 6], 15, 0xa4beea44);
    II(b, c, d, a, block[13], 21, 0x4bdecfa9);
    II(a, b, c, d, block[ 4],  6, 0xf6bb4b60);
    II(d, a, b, c, block[11], 10, 0xbebfbc70);
    II(c, d, a, b, block[ 2], 15, 0x289b7ec6);
    II(b, c, d, a, block[ 9], 21, 0xeaa127fa);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

// MD5 algorithm implementation
void md5_hash(const unsigned char* message, uint32_t length, unsigned char digest[16]) {
    uint32_t padded_length;
    unsigned char* padded_message = md5_padding(message, length, &padded_length);

    uint32_t state[4];
    state[0] = A0;
    state[1] = B0;
    state[2] = C0;
    state[3] = D0;

    for (uint32_t i = 0; i < padded_length; i += 64) {
        uint32_t block[16];
        for (int j = 0; j < 16; ++j) {
            block[j] = (uint32_t)(padded_message[i + j * 4]) |
                       ((uint32_t)(padded_message[i + j * 4 + 1]) << 8) |
                       ((uint32_t)(padded_message[i + j * 4 + 2]) << 16) |
                       ((uint32_t)(padded_message[i + j * 4 + 3]) << 24);
        }
        md5_transform(state, block);
    }

    free(padded_message);

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            digest[i * 4 + j] = (unsigned char)(state[i] >> (j * 8));
        }
    }
}

// Function to print the MD5 digest in hexadecimal format
void print_digest(const unsigned char digest[16]) {
    for (int i = 0; i < 16; ++i) {
        printf("%02x", digest[i]);
    }
    printf("\n");
}

int main() {
    char message[1000];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    // Remove trailing newline character if present
    message[strcspn(message, "\n")] = 0;

    uint32_t length = strlen(message);
    unsigned char digest[16];

    md5_hash((const unsigned char*)message, length, digest);

    printf("MD5 Hash: ");
    print_digest(digest);

    return 0;
}
