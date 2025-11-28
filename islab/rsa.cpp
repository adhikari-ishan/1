#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to calculate the Greatest Common Divisor (GCD)
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        long long temp = a;
        a = b;
        b = temp;
    }
    return a;
}

// Function to calculate the modular multiplicative inverse of 'a' modulo 'm'
long long modInverse(long long a, long long m) {
    long long m0 = m, y = 0, x = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        long long q = a / m;
        long long t = m;

        m = a % m, a = t;
        t = y;

        y = x - q * y;
        x = t;
    }

    if (x < 0)
        x += m0;

    return x;
}

// Function to perform modular exponentiation: (base^exp) % mod
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Function to generate a large prime number (simplified for demonstration)
long long generatePrime() {
    // In a real-world scenario, you would use a more robust prime generation algorithm
    // This is a very basic example and not cryptographically secure.
    long long p = rand() % 100 + 50; // Generate a number between 50 and 149
    while (1) {
        long long i;
        for (i = 2; i * i <= p; i++) {
            if (p % i == 0)
                break;
        }
        if (i * i > p)
            return p;
        p++;
    }
}

int main() {
    // Step 1: Choose two distinct prime numbers, p and q
    srand(time(NULL)); // Seed the random number generator
    long long p = generatePrime();
    long long q = generatePrime();
    while (p == q) {
        q = generatePrime(); // Ensure p and q are different
    }
    printf("Prime number p: %lld\n", p);
    printf("Prime number q: %lld\n", q);

    // Step 2: Calculate n = p * q
    long long n = p * q;
    printf("Modulus n (p * q): %lld\n", n);

    // Step 3: Calculate the totient of n, phi(n) = (p-1) * (q-1)
    long long phi_n = (p - 1) * (q - 1);
    printf("Euler's totient function phi(n): %lld\n", phi_n);

    // Step 4: Choose an integer e such that 1 < e < phi(n) and gcd(e, phi(n)) = 1 (e is the public exponent)
    long long e = rand() % (phi_n - 2) + 2;
    while (gcd(e, phi_n) != 1) {
        e = rand() % (phi_n - 2) + 2;
    }
    printf("Public exponent e: %lld\n", e);

    // Step 5: Calculate d, the modular multiplicative inverse of e modulo phi(n) (d is the private exponent)
    long long d = modInverse(e, phi_n);
    printf("Private exponent d: %lld\n", d);

    // Public key is (n, e)
    printf("\nPublic Key (n, e): (%lld, %lld)\n", n, e);

    // Private key is (n, d)
    printf("Private Key (n, d): (%lld, %lld)\n", n, d);

    // Example: Encryption and Decryption
    char message[100];
    printf("\nEnter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove trailing newline

    printf("\nEncrypting...\n");
    long long ciphertext[100];
    for (int i = 0; i < strlen(message); i++) {
        ciphertext[i] = power((long long)message[i], e, n);
        printf("%lld ", ciphertext[i]);
    }
    printf("\n");

    printf("\nDecrypting...\n");
    char decryptedMessage[100];
    for (int i = 0; i < strlen(message); i++) {
        decryptedMessage[i] = (char)power(ciphertext[i], d, n);
        printf("%c", decryptedMessage[i]);
    }
    printf("\n");
    decryptedMessage[strlen(message)] = '\0'; // Null-terminate the decrypted message

    printf("Decrypted message: %s\n", decryptedMessage);

    return 0;
}
