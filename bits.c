// bits.c - Includes helper functions for io, encode, and decode.
#include "bits.h"

#include <stdint.h>

// Returns the number of bytes given an amount of bits.
uint8_t bytes(uint8_t bits) {
    if (bits % 8 == 0) {
        return bits / 8;
    } else {
        return bits / 8 + 1;
    }
}

// Returns the bit length given a number.
int bit_length(uint16_t number) {
    int length = 0;
    while (number > 0) {
        length++;
        number >>= 1;
    }
    return length;
}

// Returns the bit of a uint8_t variable given an index i
uint8_t get_bit8(uint8_t sym, uint32_t i) {
    uint8_t mask = 1 << i;
    uint8_t result = sym & mask;
    result = result >> i;
    return result;
}

// Sets the bit of a uint8_t variable given an index i
void set_bit8(uint8_t *sym, uint32_t i) {
    uint8_t mask = 1 << i;
    *sym = *sym | mask;
    return;
}

// Clears the bit of a uint8_t variable given an index i
void clr_bit8(uint8_t *sym, uint32_t i) {
    uint8_t mask = ~(1 << i);
    *sym = *sym & mask;
    return;
}

// Returns the bit of a uint16_t variable given an index i
uint8_t get_bit16(uint16_t code, uint32_t i) {
    uint16_t mask = 1 << i;
    uint16_t result = code & mask;
    result = result >> i;
    return result;
}

// Sets the bit of a uint16_t variable given an index i
void set_bit16(uint16_t *code, uint32_t i) {
    uint16_t mask = 1 << i;
    *code = *code | mask;
    return;
}

// Clears the bit of a uint16_t variable given an index i
void clr_bit16(uint16_t *code, uint32_t i) {
    uint16_t mask = ~(1 << i);
    *code = *code & mask;
    return;
}

// Gets the bit of the buffer given an index i
uint8_t buf_get_bit(uint8_t *buf, uint32_t i) {
    uint8_t byte = buf[i / 8]; // Access byte
    //i = i % 8;
    uint8_t mask = 1 << (i % 8);
    uint8_t result = byte & mask; // Get value of the bit
    result = result >> i;
    return result;
}

// Sets the bit of the buffer given an index i
void buf_set_bit(uint8_t *buf, uint32_t i) {
    uint8_t byte = buf[i / 8]; // Access byte
    //i = i % 8;
    uint8_t mask = 1 << (i % 8);
    buf[i / 8] = byte | mask; // Set the bit
    return;
}

// Clears the bit of the buffer given an index i
void buf_clr_bit(uint8_t *buf, uint32_t i) {
    uint8_t byte = buf[i / 8]; // Access byte
    //i = i % 8;
    uint8_t mask = ~(1 << (i % 8));
    buf[i / 8] = byte & mask; // Clear the bit
    return;
}
