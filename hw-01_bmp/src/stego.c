#include <ctype.h>
#include "stego.h"

static const int SPACE_CODE = 26;
static const int DOT_CODE = 27;
static const int COMMA_CODE = 28;

int encode_symbol(char symbol) {
    if (symbol >= 'A' && symbol <= 'Z') return symbol - 'A';
    if (symbol == ' ') return SPACE_CODE;
    if (symbol == '.') return DOT_CODE;
    if (symbol == ',') return COMMA_CODE;
    return -1;
}

char decode_symbolh(int code) {
    if (code >= 0 && code <= 25) return 'A' + code;
    if (code == SPACE_CODE) return ' ';
    if (code == DOT_CODE) return '.';
    if (code == COMMA_CODE) return ',';
    return '?';
}

void insert_bit(int bit, char channel, pixel_t *p) {
    if (!p) return;
    switch (channel) {
        case 'R':
            p->r = change_bit(p->r, bit);
            break;
        case 'G':
            p->g = change_bit(p->g, bit);
            break;
        case 'B':
            p->b = change_bit(p->b, bit);
            break;
        default:
            break;
    }
}

int extract_bit(char channel, pixel_t px) {
    switch (channel) {
        case 'R': return get_bit(px.r);
        case 'G': return get_bit(px.g);
        case 'B': return get_bit(px.b);
        default:  return 0;
    }
}

int stego_insert_from_files(FILE *key, FILE *msg, image_t *img) {
    if (!key || !msg || !img) return -1;

    int ch;
    while ((ch = fgetc(msg)) != EOF) {
        char sym = (char)ch;
        int code = encode_symbol(sym);
        if (code < 0) break;

        for (int b = 0; b < 5; ++b) {
            int px_x, px_y;
            char channel;
            if (fscanf(key, "%d %d %c", &px_x, &px_y, &channel) != 3) {
                return 0;
            }
            if (px_x < 0 || px_x >= img->cols_count || px_y < 0 || px_y >= img->rows_count) {
                continue;
            }
            int bit = (code >> b) & 1;
            insert_bit(bit, channel, &img->rows[px_y][px_x]);
        }
    }
    return 0;
}

int stego_extract_to_file(FILE *key, FILE *out_msg, image_t *img) {
    if (!key || !out_msg || !img) return -1;

    int px_x, px_y;
    char channel;
    int bit_index = 0;
    int code = 0;
    while (fscanf(key, "%d %d %c", &px_x, &px_y, &channel) == 3) {
        if (px_x < 0 || px_x >= img->cols_count || px_y < 0 || px_y >= img->rows_count) {
            continue;
        }
        int bit = extract_bit(channel, img->rows[px_y][px_x]);
        code |= (bit << (bit_index % 5));
        bit_index++;
        if (bit_index % 5 == 0) {
            char sym = decode_symbol(code);
            fputc(sym, out_msg);
            code = 0;
        }
    }
    return 0;
}