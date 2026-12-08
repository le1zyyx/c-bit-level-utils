import subprocess
from pathlib import Path

import pytest


ROOT = Path(__file__).resolve().parents[1]
BUILD_DIR = ROOT / "build"


def run_binary(name: str, input_text: str) -> subprocess.CompletedProcess[str]:
    binary = BUILD_DIR / name
    return subprocess.run(
        [str(binary)],
        input=input_text,
        text=True,
        capture_output=True,
        check=False,
    )


def binary_line(output: str, label: str) -> str:
    marker = f"{label}\nBinary: "
    start = output.find(marker)
    assert start != -1, f"Missing binary block for '{label}' in output:\n{output}"
    start += len(marker)
    end = output.find("\n", start)
    assert end != -1, f"Missing newline after binary block for '{label}'"
    return output[start:end]


def field_value(output: str, label: str) -> str:
    prefix = f"{label}: "
    for line in output.splitlines():
        if line.startswith(prefix):
            return line[len(prefix) :]
    raise AssertionError(f"Missing field '{label}' in output:\n{output}")


@pytest.mark.parametrize(
    ("value", "key"),
    [
        (29, 2),
        (0, 123),
        (4294967295, 255),
        (305419896, 3735928559),
    ],
)
def test_xor_cipher_round_trip(value: int, key: int) -> None:
    result = run_binary("xor_cipher", f"{value}\n{key}\n")

    assert result.returncode == 0, result.stderr
    assert f"Original value (Decimal): {value}" in result.stdout
    assert f"Encrypted value (Decimal): {value ^ key}" in result.stdout
    assert f"Decrypted value (Decimal): {value}" in result.stdout

    original = binary_line(result.stdout, f"Original value (Decimal): {value}")
    encrypted = binary_line(result.stdout, f"Encrypted value (Decimal): {value ^ key}")
    decrypted = binary_line(result.stdout, f"Decrypted value (Decimal): {value}")

    assert len(original) == 32
    assert len(encrypted) == 32
    assert len(decrypted) == 32
    assert original == format(value, "032b")
    assert encrypted == format(value ^ key, "032b")
    assert decrypted == original


def test_xor_cipher_binary_output_for_known_case() -> None:
    result = run_binary("xor_cipher", "29\n2\n")

    assert result.returncode == 0, result.stderr
    assert binary_line(result.stdout, "Original value (Decimal): 29") == "00000000000000000000000000011101"
    assert binary_line(result.stdout, "Encrypted value (Decimal): 31") == "00000000000000000000000000011111"
    assert binary_line(result.stdout, "Decrypted value (Decimal): 29") == "00000000000000000000000000011101"


def test_xor_cipher_rejects_invalid_input() -> None:
    result = run_binary("xor_cipher", "hello\n")

    assert result.returncode != 0
    assert "Invalid input" in result.stderr


def test_float_ieee754_breakdown_for_one_point_five() -> None:
    result = run_binary("float_ieee754", "1.5\n")

    assert result.returncode == 0, result.stderr
    assert "Sign bit: 0 (+)" in result.stdout
    assert "Exponent bits: 01111111 (biased=127)" in result.stdout
    assert "Mantissa bits: 10000000000000000000000 (hex=0x400000)" in result.stdout
    assert "Classification: Normalized" in result.stdout
    assert "Unbiased exponent: 0" in result.stdout
    assert "Mantissa fraction: 0.50000000" in result.stdout
    assert "Reconstructed value: +(1.0 + 0.50000000) * 2^0 = 1.5" in result.stdout


def test_float_ieee754_breakdown_for_negative_value() -> None:
    result = run_binary("float_ieee754", "-2.0\n")

    assert result.returncode == 0, result.stderr
    assert "Sign bit: 1 (-)" in result.stdout
    assert "Exponent bits: 10000000 (biased=128)" in result.stdout
    assert "Mantissa bits: 00000000000000000000000 (hex=0x000000)" in result.stdout
    assert "Classification: Normalized" in result.stdout
    assert "Unbiased exponent: 1" in result.stdout
    assert "Reconstructed value: -(1.0 + 0.00000000) * 2^1 = -2" in result.stdout


def test_float_ieee754_handles_zero() -> None:
    result = run_binary("float_ieee754", "0\n")

    assert result.returncode == 0, result.stderr
    assert "Sign bit: 0 (+)" in result.stdout
    assert "Exponent bits: 00000000 (biased=0)" in result.stdout
    assert "Mantissa bits: 00000000000000000000000 (hex=0x000000)" in result.stdout
    assert "Classification: Zero" in result.stdout
    assert "Unbiased exponent: -126" in result.stdout
    assert "Reconstructed value: +0.00000000 * 2^-126 = 0" in result.stdout


def test_float_ieee754_rejects_invalid_input() -> None:
    result = run_binary("float_ieee754", "abc\n")

    assert result.returncode != 0
    assert "Invalid input" in result.stderr


def test_bits_hamming_distance() -> None:
    result = run_binary("bits_hamming", "29\n15\n")

    assert result.returncode == 0, result.stderr
    assert "First value (Decimal): 29" in result.stdout
    assert "Second value (Decimal): 15" in result.stdout
    assert binary_line(result.stdout, "First value (Decimal): 29") == "00000000000000000000000000011101"
    assert binary_line(result.stdout, "Second value (Decimal): 15") == "00000000000000000000000000001111"
    assert "Different bits: 2" in result.stdout


def test_bits_hamming_rejects_invalid_input() -> None:
    result = run_binary("bits_hamming", "1\nx\n")

    assert result.returncode != 0
    assert "Invalid input" in result.stderr
