#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

extern void imgCvtGrayInttoFloat(int height, int width, uint8_t* in, float* out);

#define RUNS 30
#define PRINT_LIMIT 10

// check if the conversion is correct
static int check(int h, int w, const uint8_t* in, const float* out)
{
    size_t n = (size_t)h * (size_t)w;
    for (size_t k = 0; k < n; k++)
        if (out[k] != (float)in[k] / 255.0f)
            return 0; //false
    return 1; //true
}

static double now_us(void)
{
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1e6 / (double)f.QuadPart;
}

static double time_asm(int h, int w, uint8_t* in, float* out)
{
    double total = 0.0;

    for (int r = 0; r < RUNS; r++) {
        double t0 = now_us();
        imgCvtGrayInttoFloat(h, w, in, out);
        double t1 = now_us();
        total += (t1 - t0);
    }
    return total / RUNS;
}

int main()
{
    int h, w;
	char choice;

    printf("Enter height and width: ");
    if (scanf_s("%d %d", &h, &w) != 2 || h <= 0 || w <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    size_t count = (size_t)h * (size_t)w;
    uint8_t* in = (uint8_t*)malloc(count);
    float* out = (float*)malloc(count * sizeof(float));
    if (!in || !out) {
        printf("Memory allocation failed.\n");
        free(in); free(out);
        return 1;
    }

	if (h > 5 && w > 5) {
        printf("\nSize greater than 5x5 - Randomly generated pixel values:\n");
        for (size_t k = 0; k < count; k++) {
            in[k] = (uint8_t)(rand() % 256);
        }

        if (h >= PRINT_LIMIT || w >= PRINT_LIMIT) {
            printf("\nTop 10 x 10 pixel values:\n");
            for (int r = 0; r < PRINT_LIMIT; r++) {
                for (int c = 0; c < PRINT_LIMIT; c++)
                    printf("%3d ", in[(size_t)r * w + c]);
                printf("\n");
            }
        }
        else {
            for (size_t k = 0; k < count; k++) {
                in[k] = (uint8_t)(rand() % 256);
                printf("%3d ", in[k]);

                if ((k + 1) % w == 0)
                    printf("\n");
            }
        }
	}
    else {
        printf("Do you want to input a custom pixel values? (y/n): ");
        scanf_s(" %c", &choice, 1);

        if (choice == 'y') {
            printf("\nEnter %zu pixel values (0-255):\n", count);
            for (size_t k = 0; k < count; k++) {
                int v;
                if (scanf_s("%d", &v) != 1 || v < 0 || v > 255) {
                    printf("Invalid pixel value at position %zu.\n", k);
                    free(in); free(out);
                    return 1;
                }
                in[k] = (uint8_t)v;
                scanf_s(",");
            }
        }
        else {
            printf("\nRandomly generated pixel values:\n");
            for (size_t k = 0; k < count; k++) {
                in[k] = (uint8_t)(rand() % 256);
                    printf("%3d ", in[k]);

                    if ((k + 1) % w == 0)
                        printf("\n");
            }
        }
    }
    
    imgCvtGrayInttoFloat(h, w, in, out);

    if (h > PRINT_LIMIT || w > PRINT_LIMIT) {
        printf("\nTop 10 x 10 Output:\n");
        for (int r = 0; r < PRINT_LIMIT; r++) {
            for (int c = 0; c < PRINT_LIMIT; c++)
                printf("%.2f ", out[(size_t)r * w + c]);
            printf("\n");
        }
    }
    else {
        printf("\nOutput:\n");
        for (int r = 0; r < h; r++) {
            for (int c = 0; c < w; c++)
                printf("%.2f ", out[(size_t)r * w + c]);
            printf("\n");
        }
    }

    printf("\nCorrectness check: %s\n\n", check(h, w, in, out) ? "PASS" : "FAIL");

    if((h==10 && w==10)|| (h==100 && w==100) || (h==1000 && w==1000)) {
        double avg = time_asm(h, w, in, out);
        printf("=== Timing (asm function only) ===\n");
        printf("%d x %d | average execution time of %d runs: %.3f microseconds\n", h, w, RUNS, avg);
    }

    free(in);
    free(out);
    
    return 0;
}
