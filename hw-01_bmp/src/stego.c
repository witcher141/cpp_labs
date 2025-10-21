#include <ctype.h>
#include "stego.h"

static const int SPACE_CODE = 26;
static const int DOT_CODE = 27;
static const int COMMA_CODE = 28;

int make_hash(char symbol) {
    if (symbol >= 'A' && symbol <= 'Z') return symbol - 'A';
    if (symbol == ' ') return SPACE_CODE;
    if (symbol == '.') return DOT_CODE;
    if (symbol == ',') return COMMA_CODE;
    return -1;
}

char symbol_by_hash(int code) {
    if (code >= 0 && code <= 25) return 'A' + code;
    if (code == SPACE_CODE) return ' ';
    if (code == DOT_CODE) return '.';
    if (code == COMMA_CODE) return ',';
    return '?';
}

void insert_bit(int bit, char channel, pixel_t *p) {
    if (!p) return;
    switch (channel) {
        case 'R': p->r = change_bit(p->r, bit); break;
        case 'G': p->g = change_bit(p->g, bit); break;
        case 'B': p->b = change_bit(p->b, bit); break;
        default: break;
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
