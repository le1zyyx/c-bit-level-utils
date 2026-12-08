#include <stdio.h>
#include <stdint.h>

static void print_binary_u32(uint32_t value) {
    for (int bit = 31; bit >= 0; bit--) {
        uint32_t mask = 1U << (unsigned int)bit;
        putchar((value & mask) ? '1' : '0');
    }
    putchar('\n');
}

int main(void) {
    uint32_t value = 0;
    uint32_t key = 0;

    printf("Enter a value: ");
    if (scanf("%u", &value) != 1) {
        fprintf(stderr, "Invalid input: expected an unsigned integer value.\n");
        return 1;
    }

    printf("Enter a key (number for XOR): ");
    if (scanf("%u", &key) != 1) {
        fprintf(stderr, "Invalid input: expected an unsigned integer key.\n");
        return 1;
    }

    uint32_t encrypted = value ^ key;
    uint32_t decrypted = encrypted ^ key;

    printf("\nOriginal value (Decimal): %u\nBinary: ", value);
    print_binary_u32(value);

    printf("Encrypted value (Decimal): %u\nBinary: ", encrypted);
    print_binary_u32(encrypted);

    printf("Decrypted value (Decimal): %u\nBinary: ", decrypted);
    print_binary_u32(decrypted);

    return 0;
}
