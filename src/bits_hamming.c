#include <stdio.h>

void print_binary(unsigned int n);

int main(void) {
    int x;
    int y;

    printf("Enter first integer: ");
    scanf("%d", &x);
    printf("Enter second integer: ");
    scanf("%d", &y);

    unsigned int different_bits = (unsigned int)x ^ (unsigned int)y;
    int count = 0;

    while (different_bits > 0) {
        count += different_bits & 1;
        different_bits >>= 1;
    }

    printf("\nFirst value (Decimal): %d\nBinary: ", x);
    print_binary((unsigned int)x);

    printf("Second value (Decimal): %d\nBinary: ", y);
    print_binary((unsigned int)y);

    printf("Different bits: %d\n", count);

    return 0;
}

void print_binary(unsigned int n) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}
