#include "bmp.h"

void load_bmp(FILE *input, size_t offset,
              uint32_t width, uint32_t height, int padding,
              pixel_t **pixels) {
    fseek(input, offset, SEEK_SET);

    for (uint32_t row = 0; row < height; ++row) {
        fread(pixels[row], sizeof(pixel_t), width, input);
        fseek(input, padding, SEEK_CUR);
    }
}

void crop(pixel_t **src, int x, int y,
          int crop_w, int crop_h, pixel_t **dst) {
    for (int i = 0; i < crop_h; ++i) {
        for (int j = 0; j < crop_w; ++j) {
            dst[i][j] = src[y - crop_h + 1 + i][x + j];
        }
    }
}

void rotate(pixel_t **src, int width, int height, pixel_t **rotated) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            rotated[j][height - 1 - i] = src[i][j];
        }
    }
}

void save_bmp(int width, int height, FILE *output,
              pixel_t **data, bmp_file_header_t file_hdr,
              bmp_dib_header_t dib_hdr) {
    int padding = calc_padding(width);
    uint32_t img_size = (sizeof(pixel_t) * width + padding) * height;
    uint32_t new_file_size = file_hdr.file_size - dib_hdr.image_size + img_size;

    file_hdr.file_size = new_file_size;
    dib_hdr.image_width = width;
    dib_hdr.image_height = height;
    dib_hdr.image_size = img_size;

    fwrite(&file_hdr, sizeof(file_hdr), 1, output);
    fwrite(&dib_hdr, sizeof(dib_hdr), 1, output);

    int zero = 0;
    for (int i = 0; i < height; ++i) {
        fwrite(data[i], sizeof(pixel_t), width, output);
        fwrite(&zero, padding, 1, output);
    }
}