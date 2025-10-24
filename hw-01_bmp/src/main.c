#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "stego.h"
#include "bmp.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        return 1;
    }

    const char *cmd = argv[1];

    if (strcmp(cmd, "crop-rotate") == 0) {
        if (argc != 8) {
            return 1;
        }
    } else if (strcmp(cmd, "insert") == 0) {
        if (argc != 6) {
            return 1;
        }
    } else if (strcmp(cmd, "extract") == 0) {
        if (argc != 5) {
            return 1;
        }
    } else {
        return 1;
    }

    FILE *in_bmp = fopen(argv[2], "rb");
    if (!in_bmp) {
        return 1;
    }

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

    int width = dib_hdr.image_width;
    int height = dib_hdr.image_height;
    int padding = calc_padding(width);

    image_t img;
    img.buffer = NULL;
    img.rows = NULL;
    img.rows_count = 0;
    img.cols_count = 0;

    if (create_image(&img, height, width) != 0) {
        fclose(in_bmp);
        return 1;
    }

    load_bmp(in_bmp, file_hdr.pixel_array_offset, (uint32_t)width, (uint32_t)height, padding, img.rows);

    if (strcmp(cmd, "crop-rotate") == 0) {
        const char *out_name = argv[3];
        int x = atoi(argv[4]);
        int y = atoi(argv[5]);
        int w = atoi(argv[6]);
        int h = atoi(argv[7]);

        if (w <= 0 || h <= 0) {
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }
        if (x < 0 || y < 0 || x + w > width || y + h > height) {
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        image_t crop_img;
        crop_img.buffer = NULL;
        crop_img.rows = NULL;
        crop_img.rows_count = 0;
        crop_img.cols_count = 0;

        if (create_image(&crop_img, h, w) != 0) {
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        crop(img.rows, x, y, w, h, crop_img.rows);

        image_t rot_img;
        rot_img.buffer = NULL;
        rot_img.rows = NULL;
        rot_img.rows_count = 0;
        rot_img.cols_count = 0;

        if (create_image(&rot_img, w, h) != 0) {
            destroy_image(&crop_img);
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        rotate(crop_img.rows, w, h, rot_img.rows);

        FILE *out_bmp = fopen(out_name, "wb");
        if (!out_bmp) {
            destroy_image(&rot_img);
            destroy_image(&crop_img);
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        save_bmp(h, w, out_bmp, rot_img.rows, file_hdr, dib_hdr);
        fclose(out_bmp);

        destroy_image(&rot_img);
        destroy_image(&crop_img);
    }
    else if (strcmp(cmd, "insert") == 0) {
        const char *out_name = argv[3];
        const char *key_name = argv[4];
        const char *msg_name = argv[5];

        FILE *key = fopen(key_name, "r");
        FILE *msg = fopen(msg_name, "r");
        if (!key || !msg) {
            if (key) {
                fclose(key);
            }
            if (msg) {
                fclose(msg);
            }
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        if (stego_insert_from_files(key, msg, &img) != 0) {
            fclose(key);
            fclose(msg);
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        fclose(key);
        fclose(msg);

        FILE *out_bmp = fopen(out_name, "wb");
        if (!out_bmp) {
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }
        save_bmp(img.cols_count, img.rows_count, out_bmp, img.rows, file_hdr, dib_hdr);
        fclose(out_bmp);
    }
    else if (strcmp(cmd, "extract") == 0) {
        const char *key_name = argv[3];
        const char *out_name = argv[4];

        FILE *key = fopen(key_name, "r");
        FILE *out_msg = fopen(out_name, "w");
        if (!key || !out_msg) {
            if (key) {
                fclose(key);
            }
            if (out_msg) {
                fclose(out_msg);
            }
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        if (stego_extract_to_file(key, out_msg, &img) != 0) {
            fclose(key);
            fclose(out_msg);
            destroy_image(&img);
            fclose(in_bmp);
            return 1;
        }

        fputc('\n', out_msg);

        fclose(key);
        fclose(out_msg);
    }

    destroy_image(&img);
    fclose(in_bmp);
    return 0;
}