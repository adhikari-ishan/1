#include <stdio.h>
#include <math.h>

// Function to compute (base^exp) % mod efficiently
int mod_pow(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int main() {
    // Publicly known prime (P) and primitive root (G)
    int P = 23; // Prime number
    int G = 9;  // Primitive root

    // Alice's private key
    int a = 4;
    // Bob's private key
    int b = 3;

    // Calculate public keys
    int x = mod_pow(G, a, P); // Alice's public key
    int y = mod_pow(G, b, P); // Bob's public key

    // Exchange public keys and compute shared secrets
    int ka = mod_pow(y, a, P); // Alice computes shared secret
    int kb = mod_pow(x, b, P); // Bob computes shared secret

    printf("Publicly known variables:\n");
    printf("    Prime number (P): %d\n", P);
    printf("    Primitive root (G): %d\n\n", G);

    printf("Alice's private key: %d\n", a);
    printf("Bob's private key: %d\n\n", b);

    printf("Alice's public key (x): %d\n", x);
    printf("Bob's public key (y): %d\n\n", y);

    printf("Alice's computed shared secret: %d\n", ka);
    printf("Bob's computed shared secret: %d\n", kb);

    if (ka == kb) {
        printf("\nShared secret established successfully!\n");
    } else {
        printf("\nKey exchange failed.\n");
    }

    return 0;
}

