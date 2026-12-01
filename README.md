# LBYARCH-MP2

## Performance Results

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
