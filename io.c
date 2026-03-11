// io.c - Implements functions used for reading and writing codes and symbols
// from the infile to the outfile.

#include "io.h"

#include "bits.h"
#include "code.h"
#include "endian.h"
#include "word.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static uint8_t bitbuf[BLOCK] = { 0 };
static uint8_t symbuf[BLOCK] = { 0 };
static int bitidx = 0;
static int symidx = 0;
static int EOB = -1;
uint64_t total_syms = 0;
uint64_t total_bits = 0;

// Helper function that performs reads
int read_bytes(int infile, uint8_t *buf, int to_read) {
    int total = 0;
    int bytes = 0;
    while ((bytes = read(infile, buf, to_read)) > 0) {
        total += bytes;
        to_read -= bytes;
        buf += bytes;
        if (to_read == 0) {
            break;
        }
    }
    return total;
}

// Helper function that performs writes
int write_bytes(int outfile, uint8_t *buf, int to_write) {
    int total = 0;
    int bytes = 0;
    while ((bytes = write(outfile, buf, to_write)) > 0) {
        total += bytes;
        to_write -= bytes;
        buf += bytes;
        if (to_write == 0) {
            break;
        }
    }
    return total;
}

// Reads in sizeof(FileHeader) bytes from the input file into the given header
// If the byte order is big endian, endianness is swapped
void read_header(int infile, FileHeader *header) {
    total_bits += 8 * (sizeof(FileHeader));
    read_bytes(infile, (uint8_t *) header, sizeof(FileHeader));
    if (big_endian()) {
        header->magic = swap32(header->magic);
        header->protection = swap16(header->protection);
    }
    return;
}

// Writes sizeof(FileHeader) bytes to the outfile from the given header
// If the byte order is big endian, endianness is swapped
void write_header(int outfile, FileHeader *header) {
    total_bits += 8 * (sizeof(FileHeader));
    write_bytes(outfile, (uint8_t *) header, sizeof(FileHeader));
    if (big_endian()) {
        header->magic = swap32(header->magic);
        header->protection = swap16(header->protection);
    }
    return;
}

// Reads a symbol from the infile
bool read_sym(int infile, uint8_t *sym) {
    total_syms++;
    if (symidx == 0) {
        int bytes_read = read_bytes(infile, symbuf, BLOCK);

        if (bytes_read < BLOCK) {
            EOB = bytes_read + 1; // End Of Buffer updated
        }
    }

    *sym = symbuf[symidx];
    symidx++;

    if (symidx == BLOCK) {
        symidx = 0;
    }

    return symidx == EOB ? false : true;
}

void write_pair(int outfile, uint16_t code, uint8_t sym, int bitlen) {
    if (big_endian()) {
        code = swap16(code);
    }

    total_bits += bitlen + 8;

    for (int i = 0; i < bitlen; i++) {
        if (get_bit16(code, i) == 1) {
            buf_set_bit(bitbuf, bitidx);
        } else {
            buf_clr_bit(bitbuf, bitidx);
        }
        bitidx++;
        if (bitidx == BLOCK * 8) {
            write_bytes(outfile, bitbuf, BLOCK);
            bitidx = 0;
        }
    }

    for (int i = 0; i < bitlen; i++) {
        if (get_bit8(sym, i) == 1) {
            buf_set_bit(bitbuf, bitidx);
        } else {
            buf_clr_bit(bitbuf, bitidx);
        }
        bitidx++;
        if (bitidx == BLOCK * 8) {
            write_bytes(outfile, bitbuf, BLOCK);
            bitidx = 0;
        }
    }

    return;
}

// Writes remaining pairs to the outfile
void flush_pairs(int outfile) {
    if (bitidx > 0) {
        write_bytes(outfile, bitbuf, bytes(bitidx));
        bitidx = 0;
    }
    return;
}

// Reads a code and a symbol from the input file
bool read_pair(int infile, uint16_t *code, uint8_t *sym, int bitlen) {
    if (big_endian()) {
        *code = swap16(*code);
    }

    total_bits += bitlen + 8;

    // Read code
    uint16_t tempcode = 0;
    for (int i = 0; i < bitlen; i++) {
        if (bitidx == 0) {
            read_bytes(infile, bitbuf, BLOCK);
        }
        if (buf_get_bit(bitbuf, bitidx) == 1) {
            set_bit16(&tempcode, i);
        } else {
            clr_bit16(&tempcode, i);
        }
        bitidx++;
        if (bitidx == BLOCK * 8) {
            bitidx = 0;
        }
    }
    code = &tempcode;

    // Read symbol
    uint8_t tempsym = 0;
    for (int i = 0; i < 8; i++) {
        if (bitidx == 0) {
            read_bytes(infile, bitbuf, BLOCK);
        }
        if (buf_get_bit(bitbuf, bitidx) == 1) {
            set_bit8(&tempsym, i);
        } else {
            clr_bit8(&tempsym, i);
        }
        bitidx++;
        if (bitidx == BLOCK * 8) {
            bitidx = 0;
        }
    }
    sym = &tempsym;

    if (tempcode == STOP_CODE) {
        return false;
    } else {
        return true;
    }
}

// Writes a pair to the outfile
void write_word(int outfile, Word *w) {
    for (uint32_t i = 0; i < w->len; i++) {
        total_syms++;
        symbuf[symidx] = w->syms[i];
        symidx++;
        if (symidx == BLOCK) { // buffer is filled
            write_bytes(outfile, symbuf, BLOCK);
        }
    }
    return;
}

// Writes remaining pairs to the outfile
void flush_words(int outfile) {
    if (symidx > 0) {
        write_bytes(outfile, symbuf, bytes(symidx));
        symidx = 0;
    }
    return;
}
