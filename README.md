# LBYARCH x86-to-C-interface-programming-project: Grayscale Image Conversion: uint8 to Float (C + x86-64 Assembly)

## Name and Section
Member: Weng, Lyrshe C.
Section: S30D


## Overview

This program converts a grayscale image from 8-bit unsigned integer pixels (0 to 255) to single-precision float pixels (0.0 to 1.0) using

    f = i / 255.0

- **C** (`main.c`): reads the input, allocates memory, calls the assembly function, prints the output, checks correctness, and times the call.
- **x86-64 assembly** (`convert.asm`): `imgCvtGrayInttoFloat()` does the conversion.

## Correctness check

Every output pixel is compared with the C reference `(float)in[k] / 255.0f`. The program prints `PASS` only if all pixels match exactly.

<img width="618" height="350" alt="image" src="https://github.com/user-attachments/assets/a33953e3-95a9-441c-a093-fc066682214f" />

<img width="756" height="508" alt="image" src="https://github.com/user-attachments/assets/4b30bab2-f091-47f1-821d-0dc19c3c4d6a" />


## Execution time

Each time is the average of 30 runs of the assembly function only. Pixel values were generated randomly.
| Image size  | Pixels    | Average time (µs) | Time per pixel (ns) |
|-------------|-----------|-------------------|---------------------|
| 10 x 10     | 100       | 0.490             | 4.90                |
| 100 x 100   | 10,000    | 46.087            | 4.61                |
| 1000 x 1000 | 1,000,000 | 4326.623          | 4.33                |


## Performance analysis

The execution time grows linearly with the number of pixels. Each step in the table has 100 times more pixels, and the measured time grew by about 94x from 10x10 to 100x100 and about 94x from 100x100 to 1000x1000. The time per pixel stays almost constant at roughly 4.3 to 4.9 ns, which is expected because the function does the same work for every pixel: one byte load, one integer-to-float conversion (`cvtsi2ss`), one division (`divss`), and one 4-byte store.

The 10x10 result (0.490 µs) is very short, so it is close to the shortest time the timer `QueryPerformanceCounter` can measure and is noisy. Its slightly higher time per pixel comes from the fixed cost of calling the function and reading the timer, which is a larger share of such a short run. The 100x100 and 1000x1000 results are more reliable.

The time per pixel does not increase at 1000x1000, even though that size reads 1 MB of input and writes 4 MB of output, so memory access is not the bottleneck. The loop is most likely limited by the instructions themselves. `cvtsi2ss` only writes the lowest part of xmm0 and keeps the rest, so each pixel's conversion has to wait for the previous pixel's `divss` result in xmm0. This keeps the iterations from overlapping. 


## Video

- Source code walkthrough, compilation, and execution (C and x86-64): https://youtu.be/JrbqMARxYw0

## Files

- `source\main.c`: C program file
- `source\convert.asm`: x86-64 NASM function

