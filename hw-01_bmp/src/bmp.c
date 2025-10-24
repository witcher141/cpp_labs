#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "bmp.h"

int create_image(image_t *img, int rows, int cols) {
    if (!img || rows <= 0 || cols <= 0) return -1;
    img->buffer = malloc((size_t)rows * cols * sizeof(pixel_t));
    if (!img->buffer) return -1;
    img->rows = malloc((size_t)rows * sizeof(pixel_t *));
    if (!img->rows) {
        free(img->buffer);
        img->buffer = NULL;
        return -1;
    }
    img->rows_count = rows;
    img->cols_count = cols;
    for (int i = 0; i < rows; ++i) {
        img->rows[i] = (pixel_t *)img->buffer + (size_t)i * cols;
    }
    return 0;
}

void destroy_image(image_t *img) {
    if (!img) return;
    if (img->rows) {
        free(img->rows);
        img->rows = NULL;
    }
    if (img->buffer) {
        free(img->buffer);
        img->buffer = NULL;
    }
    img->rows_count = 0;
    img->cols_count = 0;
}

void load_bmp(FILE *input, size_t offset,
              uint32_t width, uint32_t height, int padding,
              pixel_t **pixels) {
    if (!input || !pixels) return;
    if (fseek(input, offset, SEEK_SET) != 0) return;

    for (uint32_t row = 0; row < height; ++row) {
        size_t read = fread(pixels[height - 1 - row], sizeof(pixel_t), width, input);
        if (read != width) return;
        if (fseek(input, padding, SEEK_CUR) != 0) return;
    }
}

void crop(pixel_t **src, int x, int y,
          int crop_w, int crop_h, pixel_t **dst) {
    if (!src || !dst) return;

    for (int i = 0; i < crop_h; ++i) {
        for (int j = 0; j < crop_w; ++j) {
            dst[i][j] = src[y + i][x + j];
        }
    }
}

void rotate(pixel_t **src, int width, int height, pixel_t **rotated) {
    if (!src || !rotated) return;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            rotated[j][height - 1 - i] = src[i][j];
        }
    }
}

void save_bmp(int width, int height, FILE *output,
              pixel_t **data, bmp_file_header_t file_hdr,
              bmp_dib_header_t dib_hdr) {
    if (!output || !data) return;

    int padding = calc_padding(width);
    uint32_t img_size = (sizeof(pixel_t) * width + padding) * height;

    uint32_t new_file_size = file_hdr.pixel_array_offset + img_size;

    file_hdr.file_size = new_file_size;
    dib_hdr.image_width = width;
    dib_hdr.image_height = height;
    dib_hdr.image_size = img_size;

    if (fseek(output, 0, SEEK_SET) != 0) return;
    if (fwrite(&file_hdr, sizeof(file_hdr), 1, output) != 1) return;
    if (fwrite(&dib_hdr, sizeof(dib_hdr), 1, output) != 1) return;

    uint8_t zero[3] = {0, 0, 0};

    for (int i = height - 1; i >= 0; --i) {
        if (fwrite(data[i], sizeof(pixel_t), width, output) != (size_t)width) return;
        if (padding > 0) {
            if (fwrite(zero, 1, padding, output) != (size_t)padding) return;
        }
    }
}