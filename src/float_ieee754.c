#include <math.h>
#include <stdint.h>
#include <stdio.h>

static void print_bits_u32(uint32_t value, int start, int count) {
    for (int i = start; i >= start - count + 1; i--) {
        uint32_t mask = 1U << (unsigned int)i;
        putchar((value & mask) ? '1' : '0');
    }
}

static float mantissa_fraction(uint32_t mantissa_bits) {
    float fraction = 0.0f;
    for (int i = 22; i >= 0; i--) {
        uint32_t mask = 1U << (unsigned int)i;
        if ((mantissa_bits & mask) != 0U) {
            fraction += ldexpf(1.0f, i - 23);
        }
    }
    return fraction;
}

int main(void) {
    float input = 0.0f;

    printf("Enter a floating-point number: ");
    if (scanf("%f", &input) != 1) {
        fprintf(stderr, "Invalid input: expected a floating-point number.\n");
        return 1;
    }

    union {
        float f;
        uint32_t u;
    } data;
    data.f = input;

    uint32_t sign_bit = (data.u >> 31) & 1U;
    uint32_t exponent_bits = (data.u >> 23) & 0xFFU;
    uint32_t mantissa_bits = data.u & 0x7FFFFFU;

    printf("\nSign bit: %u (%c)\n", sign_bit, sign_bit ? '-' : '+');

    printf("Exponent bits: ");
    print_bits_u32(data.u, 30, 8);
    printf(" (biased=%u)\n", exponent_bits);

    printf("Mantissa bits: ");
    print_bits_u32(data.u, 22, 23);
    printf(" (hex=0x%06X)\n", mantissa_bits);

    if (exponent_bits == 0xFFU) {
        if (mantissa_bits == 0U) {
            printf("Classification: %sInfinity\n", sign_bit ? "-" : "+");
            printf("Reconstructed value: %sInfinity\n", sign_bit ? "-" : "+");
        } else {
            printf("Classification: NaN\n");
            printf("Reconstructed value: NaN\n");
        }
        return 0;
    }

    float fraction = mantissa_fraction(mantissa_bits);
    int unbiased_exponent = 0;
    float significand = 0.0f;
    float reconstructed = 0.0f;

    if (exponent_bits == 0U) {
        unbiased_exponent = -126;
        significand = fraction;
        reconstructed = ldexpf(significand, unbiased_exponent);
        printf("Classification: %s\n", (mantissa_bits == 0U) ? "Zero" : "Denormalized");
    } else {
        unbiased_exponent = (int)exponent_bits - 127;
        significand = 1.0f + fraction;
        reconstructed = ldexpf(significand, unbiased_exponent);
        printf("Classification: Normalized\n");
    }

    if (sign_bit == 1U) {
        reconstructed = -reconstructed;
    }

    printf("Unbiased exponent: %d\n", unbiased_exponent);
    printf("Mantissa fraction: %.8f\n", fraction);

    if (exponent_bits == 0U) {
        printf("Reconstructed value: %c%.8f * 2^%d = %.8g\n",
               sign_bit ? '-' : '+', fraction, unbiased_exponent, reconstructed);
    } else {
        printf("Reconstructed value: %c(1.0 + %.8f) * 2^%d = %.8g\n",
               sign_bit ? '-' : '+', fraction, unbiased_exponent, reconstructed);
    }

    return 0;
}
