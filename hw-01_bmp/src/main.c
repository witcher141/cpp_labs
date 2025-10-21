#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "stego.h"

static void *alloc_or_exit(size_t s) {
    void *p = malloc(s);
    if (!p) exit(1);
    return p;
}

static void allocate_matrix(void **buffer, pixel_t ***matrix, int rows, int cols) {
    *buffer = alloc_or_exit((size_t)rows * cols * sizeof(pixel_t));
    *matrix = alloc_or_exit((size_t)rows * sizeof(pixel_t *));
    for (int i = 0; i < rows; ++i) {
        (*matrix)[i] = (pixel_t *)(*buffer) + (size_t)i * cols;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;

    const char *cmd = argv[1];

    if (strcmp(cmd, "crop-rotate") == 0) {
        if (argc != 8) return 1;
    } else if (strcmp(cmd, "insert") == 0) {
        if (argc != 6) return 1;
    } else if (strcmp(cmd, "extract") == 0) {
        if (argc != 5) return 1;
    } else {
        return 1;
    }

    FILE *in_bmp = fopen(argv[2], "rb");
    if (!in_bmp) return 1;

    bmp_file_header_t file_hdr;
    bmp_dib_header_t dib_hdr;
    if (fread(&file_hdr, sizeof(file_hdr), 1, in_bmp) != 1 ||
        fread(&dib_hdr, sizeof(dib_hdr), 1, in_bmp) != 1) {
        fclose(in_bmp);
        return 1;
    }

    if (dib_hdr.bits_per_pixel != 24 || dib_hdr.image_height <= 0 || dib_hdr.compression != 0) {
        fclose(in_bmp);
        return 1;
    }

    uint32_t width = (uint32_t)dib_hdr.image_width;
    uint32_t height = (uint32_t)dib_hdr.image_height;
    int padding = calc_padding(width);

    void *pixel_buffer = NULL;
    pixel_t **pixels = NULL;
    allocate_matrix(&pixel_buffer, &pixels, (int)height, (int)width);
    load_bmp(in_bmp, file_hdr.pixel_array_offset, width, height, padding, pixels);

    if (strcmp(cmd, "crop-rotate") == 0) {
        const char *out_name = argv[3];
        int x = atoi(argv[4]);
        int y = atoi(argv[5]);
        int w = atoi(argv[6]);
        int h = atoi(argv[7]);

        if (w <= 0 || h <= 0) {
            fclose(in_bmp);
            free(pixel_buffer);
            free(pixels);
            return 1;
        }
        if (x < 0 || y < 0 || x + w > (int)width || y + h > (int)height) {
            fclose(in_bmp);
            free(pixel_buffer);
            free(pixels);
            return 1;
        }

        void *crop_buf = NULL;
        pixel_t **crop_matrix = NULL;
        allocate_matrix(&crop_buf, &crop_matrix, h, w);

        crop(pixels, x, y, w, h, crop_matrix);

        void *rot_buf = NULL;
        pixel_t **rot_matrix = NULL;
        allocate_matrix(&rot_buf, &rot_matrix, w, h);

        rotate(crop_matrix, w, h, rot_matrix);

        FILE *out_bmp = fopen(out_name, "wb");
        if (!out_bmp) {
            free(crop_buf); free(crop_matrix);
            free(rot_buf); free(rot_matrix);
            fclose(in_bmp);
            free(pixel_buffer); free(pixels);
            return 1;
        }
        save_bmp(h, w, out_bmp, rot_matrix, file_hdr, dib_hdr);
        fclose(out_bmp);

        free(crop_buf); free(crop_matrix);
        free(rot_buf); free(rot_matrix);
    }
    else if (strcmp(cmd, "insert") == 0) {

        const char *out_name = argv[3];
        const char *key_name = argv[4];
        const char *msg_name = argv[5];

        FILE *key = fopen(key_name, "r");
        FILE *msg = fopen(msg_name, "r");
        if (!key || !msg) {
            if (key) fclose(key);
            if (msg) fclose(msg);
            fclose(in_bmp);
            free(pixel_buffer); free(pixels);
            return 1;
        }

        int ch;
        while ((ch = fgetc(msg)) != EOF) {
            char sym = (char)ch;
            int code = make_hash(sym);
            if (code < 0) break;

            for (int b = 0; b < 5; ++b) {
                int px_x, px_y;
                char channel;
                if (fscanf(key, "%d %d %c", &px_x, &px_y, &channel) != 3) {
                    goto insert_done;
                }
                if (px_x < 0 || px_x >= (int)width || px_y < 0 || px_y >= (int)height) {
                    continue;
                }
                int bit = (code >> b) & 1;
                insert_bit(bit, channel, &pixels[px_y][px_x]);
            }
        }
    insert_done:
        fclose(key);
        fclose(msg);

        FILE *out_bmp = fopen(out_name, "wb");
        if (!out_bmp) {
            fclose(in_bmp);
            free(pixel_buffer); free(pixels);
            return 1;
        }
        save_bmp((int)width, (int)height, out_bmp, pixels, file_hdr, dib_hdr);
        fclose(out_bmp);
    }
    else if (strcmp(cmd, "extract") == 0) {
        const char *key_name = argv[3];
        const char *out_name = argv[4];

        FILE *key = fopen(key_name, "r");
        FILE *out_msg = fopen(out_name, "w");
        if (!key || !out_msg) {
            if (key) fclose(key);
            if (out_msg) fclose(out_msg);
            fclose(in_bmp);
            free(pixel_buffer); free(pixels);
            return 1;
        }

        int px_x, px_y;
        char channel;
        int bit_index = 0;
        int code = 0;
        while (fscanf(key, "%d %d %c", &px_x, &px_y, &channel) == 3) {
            if (px_x < 0 || px_x >= (int)width || px_y < 0 || px_y >= (int)height) {
                continue;
            }
            int bit = extract_bit(channel, pixels[px_y][px_x]);
            code |= (bit << (bit_index % 5));
            bit_index++;
            if (bit_index % 5 == 0) {
                char sym = symbol_by_hash(code);
                fputc(sym, out_msg);
                code = 0;
            }
        }

        fputc('\n', out_msg);

        fclose(key);
        fclose(out_msg);
    }

    fclose(in_bmp);
    free(pixel_buffer);
    free(pixels);
    return 0;
}