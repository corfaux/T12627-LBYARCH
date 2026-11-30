# T12627-LBYARCH

Machine Project 2 for the DLSU LBYARCH course.

- C FILES: Angel Arwen Reyes
- ASM FUNCTION: Ashley Paulianna Reyes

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

## Repository Structure

| File / Folder | Purpose |
|---|---|
| `intTofloat/` | Source code and other project files |
| `./cInterface.c` | C implementation for input, output, and program execution |
| `./gray2float.asm` | x86-64 Assembly implementation of the image conversion function |
| `./benchmark.c` | Automated testing for 10x10, 100x100, 1000x1000 images |
| `./test_runner.py` | Automated testing for tests TC01-TC08 |
| `docs/` | Documentation, benchmark results, and screenshots |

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

## Video Demo 

View the [program demo](https://youtu.be/1WOv32lX6CY)

### Compilation and Execution

Using Visual Studio
1. Download the zipped file of this repository.
2. Open `intTofloat.slnx` in Visual Studio
3. Build the solution then input into the program your own test cases or the tests in `\tests`

## Performance Evaluation

The execution time of the assembly conversion function was measured using the following image dimensions:

- 10 × 10 (100 pixels)
- 100 × 100 (10,000 pixels)
- 1000 × 1000 (1,000,000 pixels)

Only the execution time of the assembly conversion function was measured. Memory allocation, input generation, and output display were excluded from the benchmark.

### Execution Time Results

**System 1 Specifications**

- Processor: AMD Ryzen 7 7730U with Radeon Graphics (2.00 GHz)
- RAM: 16 GB
- Operating System: Windows 11
- Compiler: MSVC 19.52.37029 (x64)
- Assembler: NASM 2.16.01 

| Image Dimensions | Number of Pixels | Average Execution Time (ms)|
|---|---:|---:|
| 10 × 10 | 100 | 0.000563333 |
| 100 × 100 | 10,000 | 0.053926667  |
| 1000 × 1000 | 1,000,000 | 4.330243333 |

**System 2 Specifications**

- Processor: Intel CORE i7
- RAM: 16 GB 
- Operating System: Windows 11
- Compiler: MSVC 19.52.37029 (x64)
- Assembler: NASM 2.16.01 

The following includes additional timing details for the benchmark tests (Minimum and Maximum time across 30 iterations)
<img src="docs/benchmark-output.png" height="300" alt="Benchmark Output">

### Performance Analysis

**Summary Table**

| Image Dimensions | Pixels | Memory Footprint | System 1 Avg (ms) | System 1 Throughput | System 2 Avg (ms) | System 2 Throughput |
|---|---:|---:|---:|---:|---:|---:|
| 10 × 10 | 100 | 500 B | 0.000563333 | 177.5 MP/s | 0.000593333 | 168.5 MP/s |
| 100 × 100 | 10,000 | 48.83 KB | 0.053926667 | 185.4 MP/s | 0.053296667 | 187.6 MP/s |
| 1000 × 1000 | 1,000,000 | 4.77 MB | 4.330243333 | 230.9 MP/s | 4.919633333 | 203.3 MP/s |

**Key Observations:**

1. **Consistent Nanosecond Per-Pixel Speed:** The x86-64 scalar SIMD assembly implementation processes each pixel in roughly **4.33–5.93 ns** across all test cases and both test machines, confirming low loop and instruction overhead.
2. **Cross-System Comparison:** Both systems perform nearly identically at smaller sizes (~0.00056–0.00059 ms for 10×10 and ~0.053–0.054 ms for 100×100). At 1000×1000, System 1 (AMD Ryzen 7 7730U) completes the workload roughly **12% faster** than System 2 (4.33 ms vs. 4.92 ms).
3. **Sub-Linear Scaling Characteristics:** Increasing image size by 100× results in less than a 100× slowdown on both systems, showing that fixed function-call and loop-setup overhead becomes negligible at larger scales:
   - **System 1 (Ryzen 7 7730U):**
     - `100×100` is ~**96× slower** than `10×10` at about **104.5% scaling efficiency**
     - `1000×1000` is **80× slower** than `100×100` at about **124.5% scaling efficiency**
   - **System 2 (Intel Core i7):**
     - `100×100` is ~**90× slower** than `10×10` (vs. expected 100×) at about **111% scaling efficiency**
     - `1000×1000` is ~**92× slower** than `100×100` (vs. expected 100×) at about **108% scaling efficiency**
4. **Execution Stability (Min vs. Max):** Across 30 iterations on System 2, minimum and average times remain tightly clustered (e.g., `4.71 ms` min vs. `4.92 ms` avg on `1000×1000`), with minor maximum spikes (`6.29 ms`).

**Conclusion:** The performance evaluation confirms that the x86-64 assembly implementation efficiently performs grayscale image conversion from unsigned 8-bit integers to normalized floating-point values. Across both test systems, the implementation maintained relatively consistent execution times, processing up to one million pixels in approximately 4-5 ms. The observed scaling behavior indicates that the implementation handles increasing image dimensions efficiently, while the small differences between systems reflect variations in hardware performance. Overall, the results demonstrate the effectiveness of using x86-64 assembly for computationally efficient pixel-level operations.

## Program Output & Correctness Check

The correctness of the conversion was verified by checking whether the assembly function produces the expected normalized floating-point values.

For each input pixel, the expected output is calculated using:

`expected = (float)pixel / 255.0f`

The resulting values are checked against the expected values to ensure that the conversion is accurate.

The following screenshot shows the program execution and the resulting converted image.

<img src="docs/program-output.png" height="300" alt="Program Output">

The program was tested automatically using `test_runner.py` across 8 small images with varying dimensions and values. 

<img src="docs/python-test.png" height="300" alt="Python test results">

## Contributors

<table>
  <tr>
    <td>
      <a href="https://github.com/corfaux">
        <img src="https://github.com/corfaux.png" width="60" height="60" style="border-radius: 50%;" alt="Ashley Paulianna S. Reyes"/>
      </a>
    </td>
    <td><a href="https://github.com/corfaux"><b>Ashley Paulianna S. Reyes</b></a></td>
    <td>
      <a href="https://github.com/angele34">
        <img src="https://github.com/angele34.png" width="60" height="60" style="border-radius: 50%;" alt="Angel Arwen E. Reyes"/>
      </a>
    </td>
    <td><a href="https://github.com/angele34"><b>Angel Arwen E. Reyes</b></a></td>
  </tr>
</table>
