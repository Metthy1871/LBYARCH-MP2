# LBYARCH-MP2

**Members:**
Adrian Matthew Dee S30D

## I. Performance Results

All execution times were measured over 20 runs per kernel, with the average execution time reported in milliseconds (ms). Only the kernel execution was timed.

### Debug Mode

| Vector Size (n) | C Kernel (ms) | x86-64 Assembly (ms) | Faster Implementation |
|---|---:|---:|---|
| 2^20 (1,048,576) | 2.500880 | 1.169740 | Assembly (2.14x) |
| 2^24 (16,777,216) | 46.094165 | 20.216445 | Assembly (2.28x) |
| 2^30 (1,073,741,824) | 2487.855675 | 1143.215135 | Assembly (2.18x) |

**Analysis:**

In Debug mode, the x86-64 assembly implementation consistently outperformed the C implementation across all three vector sizes. The performance advantage remained relatively consistent as the vector size increased, demonstrating the assembly implementation's advantage under the Debug configuration.

### Release Mode

| Vector Size (n) | C Kernel (ms) | x86-64 Assembly (ms) | Faster Implementation |
|---|---:|---:|---|
| 2^20 (1,048,576) | 1.149835 | 1.164775 | C (1.01x) |
| 2^24 (16,777,216) | 19.356940 | 20.576805 | C (1.06x) |
| 2^30 (1,073,741,824) | 1146.780075 | 1151.201000 | C (1.00x) |

**Analysis:**

In Release mode, the C implementation slightly outperformed the assembly implementation across all three vector sizes. However, the performance differences were relatively small. These results suggest that compiler optimizations significantly improved the performance of the C implementation, allowing it to perform nearly as efficiently as the assembly kernel.

### Overall Performance Comparison

The results demonstrate that the performance advantage of handwritten assembly depends on the build configuration.

- **Debug:** Assembly consistently outperformed C.
- **Release:** C slightly outperformed assembly, although both implementations achieved nearly identical execution times.

These findings demonstrate that assembly does not necessarily outperform compiler-generated machine code. Compiler optimizations in Release mode can substantially narrow the performance gap between the two implementations.

## II. Correctness Verification

For each vector size, both kernels calculate the dot product using the same input vectors. The absolute difference between their results is then compared against an established floating-point tolerance.

The assembly implementation is considered correct when the difference between the two results does not exceed the specified tolerance.

The following checks are displayed in the program output:

- **C Result:** The dot product calculated by the C kernel, serving as the reference value.
- **Assembly Result:** The dot product calculated by the x86-64 assembly kernel.
- **Difference:** The absolute difference between the C and assembly results.
- **Tolerance:** The maximum acceptable difference between the two results.
- **Correctness:** Displays `PASS` when the difference is within the specified tolerance, and `FAIL` otherwise.

### Debug Mode

The following screenshot shows the C reference results and the corresponding x86-64 assembly results, including the correctness checks for all three vector sizes.

![Debug Mode Correctness Check](screenshots/debug_output.png)

### Release Mode

The following screenshot shows the same correctness verification under the Release configuration.

![Release Mode Correctness Check](screenshots/release_output.png)

**Results:** Both implementations produced matching results across all tested vector sizes in both Debug and Release configurations. All comparisons passed the specified floating-point tolerance.

**Note:** The correctness check establishes agreement between the C and assembly implementations. It does not independently establish mathematical accuracy. At n = 2^30, both implementations exhibit a loss of accumulation precision due to the use of single-precision floating-point arithmetic.

## III. Demo Video

[Watch the demo video](LBYARCH_MP2_Demo.mp4)
