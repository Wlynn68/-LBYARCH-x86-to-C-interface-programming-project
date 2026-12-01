# LBYARCH x86-to-C-interface-programming-project
# Grayscale Image Conversion: uint8 to Float (C + x86-64 Assembly)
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
TODO: insert screenshot or table showing the time

## Performance analysis

TODO

## Videos

- Source code walkthrough, compilation, and execution (C and x86-64): TODO

## Files

- `main.c`: C driver
- `convert.asm`: x86-64 NASM function

