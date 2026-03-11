#ifndef __BITS_H__
#define __BITS_H__

#include <stdint.h>

uint8_t bytes(uint8_t bits);

int bit_length(uint16_t number);

uint8_t get_bit8(uint8_t sym, uint32_t i);

void set_bit8(uint8_t *sym, uint32_t i);

void clr_bit8(uint8_t *sym, uint32_t i);

uint8_t get_bit16(uint16_t code, uint32_t i);

void set_bit16(uint16_t *code, uint32_t i);

void clr_bit16(uint16_t *code, uint32_t i);

uint8_t buf_get_bit(uint8_t *buf, uint32_t i);

void buf_set_bit(uint8_t *buf, uint32_t i);

void buf_clr_bit(uint8_t *buf, uint32_t i);

#endif
