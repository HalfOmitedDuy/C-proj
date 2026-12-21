#include "image.h"
#include <stdio.h>
#include <stdlib.h>

static void flush_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // discard remaining input on the current line
    }
}

static void print_menu(void) {
    printf("\n=== PGM Image Processor ===\n");
    printf("1.  Load PGM image (P2/P5)\n");
    printf("2.  Display image info & ASCII preview\n");
    printf("3.  Save image as P2 (ASCII)\n");
    printf("4.  Save image as P5 (Binary)\n");
    printf("5.  Invert colors\n");
    printf("6.  Adjust brightness\n");
    printf("7.  Adjust contrast\n");
    printf("8.  Flip horizontal\n");
    printf("9.  Flip vertical\n");
    printf("10. Rotate 90 CW\n");
    printf("11. Rotate 90 CCW\n");
    printf("0.  Exit\n");
    printf("Choice: ");
}

int main(void) {
    PGMImage *img = NULL; // Track ảnh, mặc định chưa có là NULL
    int choice = -1;    // Vẫn là như trên
    char path[256]; // Đường dẫn file, tối đa 255 ký tự + null terminator

    while (1) { //Loop
        print_menu();
        int status = scanf("%d", &choice); // "Count of items" - chỉ ký tự
        if (status == EOF) {
            printf("\nEOF received. Exiting.\n"); //Sửa nhanh lỗi Ctrl + D
            break;
        }
        if (status != 1) { //Chặn lỗi nhập chữ thay vì số
            fprintf(stderr, "Invalid input. Please enter a number.\n");
            flush_stdin_line();
            continue;
        }

        if (choice == 0) {
            break;
        }

        // Kiểm tra với những lựa chọn 2-11 (do cần có ảnh lên hệ thống))
        if (choice >= 2 && choice <= 11 && !img) {
            printf("No image loaded. Please load an image first (Option 1).\n");
            continue;
        }

        // Chia Case thôi
        switch (choice) {
            case 1:
                printf("Enter input PGM path: ");
                if (scanf("%255s", path) == 1) {
                    PGMImage *loaded = read_pgm(path);
                    if (loaded) {
                        free_image(img);
                        img = loaded;
                        printf("Loaded '%s' successfully.\n", path);
                    }
                } else {
                    flush_stdin_line();
                }
                break;

            case 2:
                display_pgm(img);
                break;

            case 3:
                printf("Enter output P2 path: ");
                if (scanf("%255s", path) == 1) {
                    if (write_pgm(path, img, PGM_P2) == 0) {
                        printf("Saved P2 to '%s'.\n", path);
                    }
                } else {
                    flush_stdin_line();
                }
                break;

            case 4:
                printf("Enter output P5 path: ");
                if (scanf("%255s", path) == 1) {
                    if (write_pgm(path, img, PGM_P5) == 0) {
                        printf("Saved P5 to '%s'.\n", path);
                    }
                } else {
                    flush_stdin_line();
                }
                break;

            case 5:
                invert_image(img);
                printf("Colors inverted.\n");
                break;

            case 6: {
                int delta = 0;
                printf("Enter brightness delta (-255 to 255): ");
                if (scanf("%d", &delta) == 1) {
                    adjust_brightness(img, delta);
                    printf("Brightness adjusted by %d.\n", delta);
                } else {
                    fprintf(stderr, "Invalid brightness value.\n");
                    flush_stdin_line();
                }
                break;
            }

            case 7: {
                double factor = 1.0;
                printf("Enter contrast factor (e.g., 0.5 to 2.0): ");
                if (scanf("%lf", &factor) == 1) {
                    adjust_contrast(img, factor);
                    printf("Contrast adjusted by %.2f.\n", factor);
                } else {
                    fprintf(stderr, "Invalid contrast factor.\n");
                    flush_stdin_line();
                }
                break;
            }

            case 8:
                flip_horizontal(img);
                printf("Flipped horizontally.\n");
                break;

            case 9:
                flip_vertical(img);
                printf("Flipped vertically.\n");
                break;

            case 10: {
                PGMImage *rot = rotate_90_cw(img);
                if (rot) {
                    free_image(img);
                    img = rot;
                    printf("Rotated 90 degrees clockwise.\n");
                } else {
                    fprintf(stderr, "Rotation failed.\n");
                }
                break;
            }

            case 11: {
                PGMImage *rot = rotate_90_ccw(img);
                if (rot) {
                    free_image(img);
                    img = rot;
                    printf("Rotated 90 degrees counter-clockwise.\n");
                } else {
                    fprintf(stderr, "Rotation failed.\n");
                }
                break;
            }

            default: // Chặn lỗi nhập số ngoài menu
                printf("Unknown option.\n");
                break;
        }
    }

    free_image(img);
    return 0;
}