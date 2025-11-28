#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef uint64_t ull;

// Function to perform (base^exp) % mod efficiently
ull modpow(ull base, ull exp, ull mod) {
    ull result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Miller-Rabin test for a single base
int millerTest(ull d, ull n) {
    ull a = 2 + rand() % (n - 4); // random base in [2, n-2]
    ull x = modpow(a, d, n);

    if (x == 1 || x == n - 1)
        return 1;

    while (d != n - 1) {
        x = (x * x) % n;
        d *= 2;
        if (x == 1) return 0;
        if (x == n - 1) return 1;
    }
    return 0;
}

// Returns 1 if n is probably prime, 0 if composite
int isPrime(ull n, int k) {
    if (n <= 1 || n == 4) return 0;
    if (n <= 3) return 1;

    ull d = n - 1;
    while (d % 2 == 0)
        d /= 2;

    for (int i = 0; i < k; i++)
        if (!millerTest(d, n))
            return 0;
    return 1;
}

int main() {
    ull n;
    int k = 5; // Number of iterations (higher = more accuracy)
    srand(time(NULL));

    printf("Enter a number to test for primality: ");
    scanf("%llu", &n);

    if (isPrime(n, k))
        printf("%llu is probably prime.\n", n);
    else
        printf("%llu is composite.\n", n);

    return 0;
}

