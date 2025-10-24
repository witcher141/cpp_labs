#ifndef BMP_H
#define BMP_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t signature;
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t pixel_array_offset;
} bmp_file_header_t;

typedef struct {
    uint32_t header_size;
    int32_t  image_width;
    int32_t  image_height;
    uint16_t color_planes;
    uint16_t bits_per_pixel;
    uint32_t compression;
    uint32_t image_size;
    int32_t  x_pixels_per_meter;
    int32_t  y_pixels_per_meter;
    uint32_t colors_in_palette;
    uint32_t important_colors;
} bmp_dib_header_t;
#pragma pack(pop)

typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} pixel_t;

typedef struct {
    void *buffer;
    pixel_t **rows;
    int rows_count;
    int cols_count;
} image_t;

static inline int calc_padding(int width) {
    return (4 - (width * sizeof(pixel_t)) % 4) % 4;
}

int create_image(image_t *img, int rows, int cols);
void destroy_image(image_t *img);

void load_bmp(FILE *input, size_t offset,
              uint32_t width, uint32_t height, int padding,
              pixel_t **pixels);

void crop(pixel_t **src, int x, int y,
          int crop_w, int crop_h, pixel_t **dst);

void rotate(pixel_t **src, int width, int height, pixel_t **rotated);

void save_bmp(int width, int height, FILE *output,
              pixel_t **data, bmp_file_header_t file_hdr,
              bmp_dib_header_t dib_hdr);

#endif