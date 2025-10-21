#include <stdlib.h>
#include "stego.h"

static void allocate_matrix(void **buffer, pixel_t ***matrix, int rows, int cols) {
    *buffer = malloc(rows * cols * sizeof(pixel_t));
    *matrix = malloc(rows * sizeof(pixel_t *));
    for (int i = 0; i < rows; ++i) {
        (*matrix)[i] = (pixel_t *)(*buffer) + i * cols;
    }
}

int main(int argc, char **argv) {
    if (argc < 3)
        return 1;

    FILE *input = fopen(argv[2], "rb");
    if (!input)
        return 1;

    bmp_file_header_t file_hdr;
    bmp_dib_header_t dib_hdr;
    fread(&file_hdr, sizeof(file_hdr), 1, input);
    fread(&dib_hdr, sizeof(dib_hdr), 1, input);

    uint32_t width = dib_hdr.image_width;
    uint32_t height = dib_hdr.image_height;
    int padding = calc_padding(width);

    void *pixel_buffer = NULL;
    pixel_t **pixels = NULL;
    allocate_matrix(&pixel_buffer, &pixels, height, width);
    load_bmp(input, file_hdr.pixel_array_offset, width, height, padding, pixels);

    if (strcmp(argv[1], "crop-rotate") == 0 && argc == 8) {
        int x = atoi(argv[4]);
        int y = atoi(argv[5]);
        int w = atoi(argv[6]);
        int h = atoi(argv[7]);

        if (x >= 0 && y >= 0 && x + w <= (int)width && y + h <= (int)height) {
            void *crop_buf = NULL;
            pixel_t **crop_matrix = NULL;
            allocate_matrix(&crop_buf, &crop_matrix, h, w);
            crop(pixels, x, (height - 1) - y, w, h, crop_matrix);

            void *rot_buf = NULL;
            pixel_t **rot_matrix = NULL;
            allocate_matrix(&rot_buf, &rot_matrix, w, h);
            rotate(crop_matrix, w, h, rot_matrix);

            FILE *output = fopen(argv[3], "wb");
            if (output) {
                save_bmp(h, w, output, rot_matrix, file_hdr, dib_hdr);
                fclose(output);
            }

            free(crop_buf);
            free(crop_matrix);
            free(rot_buf);
            free(rot_matrix);
        }
    }

    else if (strcmp(argv[1], "insert") == 0 && argc == 6) {
        FILE *key = fopen(argv[4], "r");
        FILE *msg = fopen(argv[5], "r");
        if (!key || !msg) {
            fclose(input);
            return 1;
        }

        char symbol;
        while (fscanf(msg, "%c", &symbol) != EOF) {
            int hash = make_hash(symbol);
            if (hash == 404) break;
            for (int i = 0; i < 5; ++i) {
                int px_x, px_y;
                char channel;
                fscanf(key, "%d %d %c", &px_x, &px_y, &channel);
                px_y = (height - 1) - px_y;
                int bit = (hash >> i) & 1;
                insert_bit(bit, channel, &pixels[px_y][px_x]);
            }
        }

        FILE *output = fopen(argv[3], "wb");
        if (output) {
            save_bmp(width, height, output, pixels, file_hdr, dib_hdr);
            fclose(output);
        }

        fclose(key);
        fclose(msg);
    }

    else if (strcmp(argv[1], "extract") == 0 && argc == 5) {
        FILE *key = fopen(argv[3], "r");
        FILE *msg = fopen(argv[4], "w");
        if (!key || !msg) {
            fclose(input);
            return 1;
        }

        int px_x, px_y, bit_pos = 0, hash = 0;
        char channel;
        while (fscanf(key, "%d %d %c", &px_x, &px_y, &channel) != EOF) {
            px_y = (height - 1) - px_y;
            int bit = extract_bit(channel, pixels[px_y][px_x]);
            hash |= (bit << bit_pos++);
            if (bit_pos == 5) {
                fputc(symbol_by_hash(hash), msg);
                bit_pos = 0;
                hash = 0;
            }
        }

        fclose(key);
        fclose(msg);
    }

    fclose(input);
    free(pixel_buffer);
    free(pixels);
    return 0;
}