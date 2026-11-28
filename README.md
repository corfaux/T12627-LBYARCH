# T12627-LBYARCH

Machine Project 2 for the DLSU LBYARCH course.

## Overview

This project implements grayscale image conversion from an integer-based representation to a floating-point representation using **C and x86-64 Assembly**.

The main function, `imgCvtGrayInttoFloat()`, converts each grayscale pixel from an unsigned 8-bit integer (`uint8_t`) to a normalized single-precision floating-point value (`float`).

Each pixel is normalized by dividing its original value by 255:

$$
\text{floatPixel} = \frac{\text{intPixel}}{255.0}
$$

This produces floating-point values within the range of 0.0 to 1.0.

## Technologies Used

- C
- x86-64 NASM Assembly
- Microsoft Visual C Compiler (MSVC)

## Specifications

The program implements the following functionality:

1. Accepts the image dimensions (height and width).
2. Reads grayscale pixel values ranging from 0 to 255.
3. Converts each integer pixel into a normalized floating-point value using x86-64 Assembly.
4. Displays the resulting floating-point image with two decimal places.

The image is represented as a one-dimensional array, with the total number of pixels calculated as `height × width`.

### Implementation

**C**
- Handles user input and output.
- Allocates memory for the input and output image arrays.
- Calls the assembly conversion function.
- Displays the converted image.

**x86-64 Assembly**
- Implements `imgCvtGrayInttoFloat()`.
- Processes each pixel individually.
- Uses scalar SIMD floating-point instructions to convert integer pixel values into normalized floating-point values.

## Quick Start

### Prerequisites

- Windows operating system
- NASM assembler
- Visual Studio C/C++ compiler (MSVC)

### Compilation and Execution

todo

Enter the image dimensions and grayscale pixel values when prompted.

## Performance Evaluation

The execution time of the assembly conversion function was measured using the following image dimensions:

- 10 × 10 (100 pixels)
- 100 × 100 (10,000 pixels)
- 1000 × 1000 (1,000,000 pixels)

Only the execution time of the assembly conversion function was measured. Memory allocation, input generation, and output display were excluded from the benchmark.

### Execution Time Results

**System Specifications**

- Processor: [Processor model]
- RAM: [Amount of RAM]
- Operating System: [Windows version]
- Compiler: [MSVC version]
- Assembler: NASM [version]

| Image Dimensions | Number of Pixels | Execution Time |
|---|---:|---:|
| 10 × 10 | 100 | [Time] |
| 100 × 100 | 10,000 | [Time] |
| 1000 × 1000 | 1,000,000 | [Time] |

*Execution times are reported in [nanoseconds/microseconds/milliseconds].*

### Performance Analysis

todo

## Correctness Check

The correctness of the conversion was verified by checking whether the assembly function produces the expected normalized floating-point values.

For each input pixel, the expected output is calculated using:

`expected = (float)pixel / 255.0f`

The resulting values are checked against the expected values to ensure that the conversion is accurate.

### Program Output

The following screenshot shows the program execution and the resulting converted image.

![Program output and correctness check](docs/program-output.png)

## Repository Structure

| File / Folder | Purpose |
|---|---|
| `cInterface.c` | C implementation for input, output, and program execution |
| `imgCvtGrayInttoFloat.asm` | x86-64 Assembly implementation of the image conversion function |
| `docs/` | Documentation, benchmark results, and screenshots |
