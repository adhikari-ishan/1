#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to calculate (base^exp) % mod efficiently
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Function to find a primitive root modulo p (simplified and not always guaranteed)
long long findPrimitiveRoot(long long p) {
    // This is a very basic and inefficient way to find a primitive root.
    // In practice, finding a primitive root can be more complex.
    for (long long g = 2; g < p; g++) {
        long long order = 1;
        long long val = g;
        while (val != 1) {
            val = (val * g) % p;
            order++;
            if (order > p - 1) break; // Optimization to avoid infinite loops
        }
        if (order == p - 1) {
            return g;
        }
    }
    return -1; // Primitive root not found (shouldn't happen for primes)
}

int main() {
    // Publicly known parameters
    long long p; // A large prime number
    long long g; // A primitive root modulo p

    // In a real-world scenario, p and g would be agreed upon beforehand.
    // For this simple example, we'll generate a small prime and find a primitive root.
    srand(time(NULL));
    p = 23; // A sample prime
    g = 5;  // A primitive root of 23

    printf("Publicly known parameters:\n");
    printf("Prime p: %lld\n", p);
    printf("Primitive root g: %lld\n", g);

    // Alice's private key (secret)
    long long a = rand() % (p - 2) + 2; // 1 < a < p-1
    printf("\nAlice's private key (a): %lld\n", a);

    // Alice calculates her public value A
    long long A = power(g, a, p);
    printf("Alice's public value (A): %lld\n", A);

    // Bob's private key (secret)
    long long b = rand() % (p - 2) + 2; // 1 < b < p-1
    printf("\nBob's private key (b): %lld\n", b);

    // Bob calculates his public value B
    long long B = power(g, b, p);
    printf("Bob's public value (B): %lld\n", B);

    // Alice calculates the shared secret key
    long long secretKeyAlice = power(B, a, p);
    printf("\nAlice's calculated secret key: %lld\n", secretKeyAlice);

    // Bob calculates the shared secret key
    long long secretKeyBob = power(A, b, p);
    printf("Bob's calculated secret key: %lld\n", secretKeyBob);

    // Check if the shared secrets match
    if (secretKeyAlice == secretKeyBob) {
        printf("\nShared secret key successfully established: %lld\n", secretKeyAlice);
    } else {
        printf("\nError: Shared secret keys do not match!\n");
    }

    return 0;
}
