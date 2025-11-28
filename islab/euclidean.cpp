#include <stdio.h>

// Function to implement the Euclidean Algorithm to find the GCD
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    int num1, num2;

    printf("Enter two positive integers: ");
    if (scanf("%d %d", &num1, &num2) != 2) {
        printf("Invalid input. Please enter two integers.\n");
        return 1;
    }

    if (num1 <= 0 || num2 <= 0) {
        printf("Please enter positive integers.\n");
        return 1;
    }

    int greatestCommonDivisor = gcd(num1, num2);

    printf("The Greatest Common Divisor (GCD) of %d and %d is %d\n", num1, num2, greatestCommonDivisor);

    return 0;
}
