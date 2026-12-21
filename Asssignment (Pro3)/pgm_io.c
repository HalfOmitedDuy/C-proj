#include "image.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Memory Management

PGMImage *create_image(int width, int height, int max_val) {
    if (width <= 0 || height <= 0 || max_val <= 0 || max_val > 255) {
        return NULL;
    }

    PGMImage *img = (PGMImage *)malloc(sizeof(PGMImage));
    if (!img) {
        return NULL;
    }

    img->width = width;
    img->height = height;
    img->max_val = max_val;

    img->pixels = (unsigned char **)malloc((size_t)height * sizeof(unsigned char *));
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    for (int r = 0; r < height; r++) {
        img->pixels[r] = (unsigned char *)calloc((size_t)width, sizeof(unsigned char));
        if (!img->pixels[r]) {
            // Rollback previously allocated rows on failure
            for (int i = 0; i < r; i++) {
                free(img->pixels[i]);
            }
            free(img->pixels);
            free(img);
            return NULL;
        }
    }

    return img;
}

void free_image(PGMImage *img) {
    if (!img) {
        return;
    }
    if (img->pixels) {
        for (int r = 0; r < img->height; r++) {
            free(img->pixels[r]);
        }
        free(img->pixels);
    }
    free(img);
}

// File I/O & Display

// Helper: skip whitespace and '#' comment lines in PGM headers
static void skip_ws_and_comments(FILE *fp) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (isspace(c)) {
            continue;
        }
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
                // discard comment
            }
            continue;
        }
        ungetc(c, fp);
        break;
    }
}

PGMImage *read_pgm(const char *filename) {
    if (!filename) {
        fprintf(stderr, "Error: NULL filename.\n");
        return NULL;
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file for reading");
        return NULL;
    }

    char magic[3] = {0};
    if (fscanf(fp, "%2s", magic) != 1) {
        fprintf(stderr, "Error: Failed to read PGM magic number.\n");
        fclose(fp);
        return NULL;
    }

    int is_binary = 0;
    if (strcmp(magic, "P5") == 0) {
        is_binary = 1;
    } else if (strcmp(magic, "P2") != 0) {
        fprintf(stderr, "Error: Unsupported format '%s' (expected P2 or P5).\n", magic);
        fclose(fp);
        return NULL;
    }

    int width = 0, height = 0, max_val = 0;

    skip_ws_and_comments(fp);
    if (fscanf(fp, "%d", &width) != 1 || width <= 0) {
        fprintf(stderr, "Error: Invalid or missing width.\n");
        fclose(fp);
        return NULL;
    }

    skip_ws_and_comments(fp);
    if (fscanf(fp, "%d", &height) != 1 || height <= 0) {
        fprintf(stderr, "Error: Invalid or missing height.\n");
        fclose(fp);
        return NULL;
    }

    skip_ws_and_comments(fp);
    if (fscanf(fp, "%d", &max_val) != 1 || max_val <= 0 || max_val > 255) {
        fprintf(stderr, "Error: Invalid max_val (must be 1..255).\n");
        fclose(fp);
        return NULL;
    }

    // Consume the single whitespace character separating header from pixel data
    int sep = fgetc(fp);
    if (sep == EOF || !isspace(sep)) {
        fprintf(stderr, "Error: Malformed header before pixel data.\n");
        fclose(fp);
        return NULL;
    }

    PGMImage *img = create_image(width, height, max_val);
    if (!img) {
        fprintf(stderr, "Error: Memory allocation failed for %dx%d image.\n", width, height);
        fclose(fp);
        return NULL;
    }

    if (is_binary) {
        for (int r = 0; r < height; r++) {
            size_t read_count = fread(img->pixels[r], sizeof(unsigned char), (size_t)width, fp);
            if (read_count != (size_t)width) {
                fprintf(stderr, "Error: Unexpected EOF while reading P5 binary data at row %d.\n", r);
                free_image(img);
                fclose(fp);
                return NULL;
            }
        }
    } else {
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                int val;
                if (fscanf(fp, "%d", &val) != 1 || val < 0 || val > max_val) {
                    fprintf(stderr, "Error: Invalid or missing P2 pixel at (%d, %d).\n", r, c);
                    free_image(img);
                    fclose(fp);
                    return NULL;
                }
                img->pixels[r][c] = (unsigned char)val;
            }
        }
    }

    fclose(fp);
    return img;
}

int write_pgm(const char *filename, const PGMImage *img, PGMFormat format) {
    if (!filename || !img || !img->pixels) {
        fprintf(stderr, "Error: Invalid arguments to write_pgm.\n");
        return -1;
    }

    FILE *fp = fopen(filename, format == PGM_P5 ? "wb" : "w");
    if (!fp) {
        perror("Error opening file for writing");
        return -1;
    }

    if (format == PGM_P5) {
        fprintf(fp, "P5\n%d %d\n%d\n", img->width, img->height, img->max_val);
        for (int r = 0; r < img->height; r++) {
            if (fwrite(img->pixels[r], sizeof(unsigned char), (size_t)img->width, fp) != (size_t)img->width) {
                fprintf(stderr, "Error: Failed writing P5 pixel data at row %d.\n", r);
                fclose(fp);
                return -1;
            }
        }
    } else if (format == PGM_P2) {
        fprintf(fp, "P2\n%d %d\n%d\n", img->width, img->height, img->max_val);
        for (int r = 0; r < img->height; r++) {
            for (int c = 0; c < img->width; c++) {
                fprintf(fp, "%d%c", img->pixels[r][c], (c == img->width - 1) ? '\n' : ' ');
            }
        }
    } else {
        fprintf(stderr, "Error: Unknown PGMFormat.\n");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

void display_pgm(const PGMImage *img) {
    if (!img || !img->pixels) {
        printf("No image loaded.\n");
        return;
    }

    printf("\n--- PGM Image Info ---\n");
    printf("Dimensions : %d x %d (W x H)\n", img->width, img->height);
    printf("Max Value  : %d\n", img->max_val);

    // Downscaled ASCII preview (fits inside ~60x30 terminal box)
    const char *ramp = " .:-=+*#%@";
    int ramp_len = 10;

    int step_y = (img->height > 30) ? (img->height / 30) : 1;
    int step_x = (img->width > 60) ? (img->width / 60) : 1;

    printf("--- ASCII Preview ---\n");
    for (int r = 0; r < img->height; r += step_y) {
        for (int c = 0; c < img->width; c += step_x) {
            int idx = (img->pixels[r][c] * (ramp_len - 1)) / img->max_val;
            putchar(ramp[idx]);
        }
        putchar('\n');
    }
    printf("---------------------\n");
}