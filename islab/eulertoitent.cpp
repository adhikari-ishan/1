#include <stdio.h>

// Function to calculate the Euler Totient Function phi(n)
unsigned int eulerTotient(unsigned int n) {
    unsigned int result = n; // Initialize result as n

    // Consider all prime factors of n and subtract their multiples from result
    for (unsigned int p = 2; p * p <= n; p++) {
        // Check if p is a prime factor
        if (n % p == 0) {
            // If yes, then update result by subtracting multiples of p
            while (n % p == 0)
                n /= p;
            result -= result / p;
        }
    }

    // If n has a prime factor greater than sqrt(n)
    // (there can be at-most one such prime factor)
    if (n > 1)
        result -= result / n;
    return result;
}

int main() {
    unsigned int num;

    printf("Enter a positive integer: ");
    if (scanf("%u", &num) != 1) {
        printf("Invalid input. Please enter a positive integer.\n");
        return 1;
    }

    unsigned int phi = eulerTotient(num);

    printf("Euler's Totient Function phi(%u) = %u\n", num, phi);

    return 0;
}
