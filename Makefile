CC = cc
CFLAGS = -Wall -Wextra -Werror -std=c11
LDFLAGS =
LDLIBS_FLOAT = -lm
PYTHON ?= python3

BUILD_DIR = build
SRC_DIR = src

TARGETS = $(BUILD_DIR)/xor_cipher $(BUILD_DIR)/float_ieee754 $(BUILD_DIR)/bits_hamming

.PHONY: all build test clean

all: build

build: $(TARGETS)

$(BUILD_DIR)/xor_cipher: $(SRC_DIR)/xor_cipher.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

$(BUILD_DIR)/float_ieee754: $(SRC_DIR)/float_ieee754.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS_FLOAT)

$(BUILD_DIR)/bits_hamming: $(SRC_DIR)/bits_hamming.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

test: build
	$(PYTHON) -m pytest -q tests

clean:
	rm -rf $(BUILD_DIR) .pytest_cache tests/__pycache__
