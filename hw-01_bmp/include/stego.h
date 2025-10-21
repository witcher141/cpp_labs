#ifndef STEGO_H
#define STEGO_H

#include <stdio.h>
#include <string.h>
#include "bmp.h"

static inline uint8_t change_bit(uint8_t byte, int bit) {
    return (byte & ~1u) | (bit & 1u);
}

static inline int get_bit(uint8_t byte) {
    return byte & 1u;
}


int make_hash(char symbol);
char symbol_by_hash(int code);

void insert_bit(int bit, char channel, pixel_t *p);
int extract_bit(char channel, pixel_t px);

#endif