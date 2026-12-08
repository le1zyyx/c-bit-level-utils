#include <stdint.h>
#include <stdio.h>

static void print_binary_u32(uint32_t value) {
    for (int bit = 31; bit >= 0; bit--) {
        uint32_t mask = 1U << (unsigned int)bit;
        putchar((value & mask) ? '1' : '0');
    }
    putchar('\n');
}

int main(void) {
    int left = 0;
    int right = 0;

    printf("Enter first integer: ");
    if (scanf("%d", &left) != 1) {
        fprintf(stderr, "Invalid input: expected an integer value.\n");
        return 1;
    }

    printf("Enter second integer: ");
    if (scanf("%d", &right) != 1) {
        fprintf(stderr, "Invalid input: expected an integer value.\n");
        return 1;
    }

    uint32_t lhs = (uint32_t)left;
    uint32_t rhs = (uint32_t)right;
    uint32_t different_bits = lhs ^ rhs;

    unsigned int distance = 0;
    while (different_bits != 0U) {
        distance += (unsigned int)(different_bits & 1U);
        different_bits >>= 1;
    }

    printf("\nFirst value (Decimal): %d\nBinary: ", left);
    print_binary_u32(lhs);

    printf("Second value (Decimal): %d\nBinary: ", right);
    print_binary_u32(rhs);

    printf("Different bits: %u\n", distance);
    return 0;
}
