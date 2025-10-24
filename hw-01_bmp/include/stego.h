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


int encode_symbol(char symbol);
char decode_symbol(int code);

void insert_bit(int bit, char channel, pixel_t *p);
int extract_bit(char channel, pixel_t px);

int stego_insert_from_files(FILE *key, FILE *msg, image_t *img);
int stego_extract_to_file(FILE *key, FILE *out_msg, image_t *img);

#endif