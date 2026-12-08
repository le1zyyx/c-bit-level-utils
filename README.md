# c-bit-level-utils

## Overview

I built this repository as a small collection of low-level C utilities focused on bitwise operations and IEEE 754 floating-point inspection. The project includes an XOR cipher demo, a Hamming distance calculator, and a tool that breaks down a 32-bit float into its sign, exponent, and mantissa fields.

## Bitwise & IEEE 754 Concepts

- XOR cipher: the same key applied twice restores the original value (`value ^ key ^ key == value`).
- Binary inspection: each utility prints 32-bit values so the bit-level result is visible.
- Hamming distance: counting set bits in `a ^ b` shows how many bit positions differ.
- IEEE 754 single precision: a `float` is stored as 1 sign bit, 8 exponent bits (biased by 127), and 23 mantissa bits.
- Normalized values: `value = (-1)^sign * (1 + fraction) * 2^(exponent - 127)`.
- Special cases: the inspector handles zero, denormalized values, infinity, and NaN.

## Building & Running

Requirements:

- A C compiler with C11 support (`cc`, `clang`, or `gcc`)
- `make`
- Python 3 with `pytest` for the test suite

Build all utilities:

```sh
make build
```

Run the XOR cipher demo:

```sh
./build/xor_cipher
```

Run the IEEE 754 inspector:

```sh
./build/float_ieee754
```

Run the Hamming distance utility:

```sh
./build/bits_hamming
```

Clean build artifacts:

```sh
make clean
```

## Testing

The test suite compiles the binaries and checks XOR round-trip behavior, binary formatting, and IEEE 754 sign/exponent/mantissa breakdown.

```sh
python3 -m pip install pytest
make test
```

## Repository Structure

```text
.
├── .github/workflows/ci.yml   # CI build and test workflow
├── Makefile                   # build, test, clean targets
├── README.md
├── src/
│   ├── bits_hamming.c         # Hamming distance between two integers
│   ├── float_ieee754.c        # IEEE 754 float bit-field inspector
│   └── xor_cipher.c           # XOR encrypt/decrypt demo with binary output
└── tests/
    └── test_c_utils.py        # automated checks for compiled utilities
```
