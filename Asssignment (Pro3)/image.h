#ifndef IMAGE_H
#define IMAGE_H

typedef struct {
    int width;
    int height;
    int max_val;
    unsigned char **pixels; // 2D array: pixels[row][col]
} PGMImage;

typedef enum {
    PGM_P2 = 2, // ASCII
    PGM_P5 = 5  // Binary
} PGMFormat;

// --- Memory & File I/O (pgm_io.c) ---
PGMImage *create_image(int width, int height, int max_val);
void free_image(PGMImage *img);
PGMImage *read_pgm(const char *filename);
int write_pgm(const char *filename, const PGMImage *img, PGMFormat format);
void display_pgm(const PGMImage *img);

// --- Point Operations (pixel_ops.c) ---
void invert_image(PGMImage *img);
void adjust_brightness(PGMImage *img, int delta);
void adjust_contrast(PGMImage *img, double factor);

// --- Geometric Operations (geo_ops.c) ---
void flip_horizontal(PGMImage *img);
void flip_vertical(PGMImage *img);
PGMImage *rotate_90_cw(const PGMImage *img);
PGMImage *rotate_90_ccw(const PGMImage *img);

#endif // IMAGE_H