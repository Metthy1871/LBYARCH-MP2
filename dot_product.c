#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <windows.h>

#define REPEAT_COUNT 20

void dot_product_asm(const float* A, const float* B, int n, float* sdot);

static volatile float benchmark_sink;

__declspec(noinline)

void dot_product_c(const float* A, const float* B, int n, float* sdot) {
    
    float sum = 0.0f;

    for (int i = 0; i < n; i++) {
        sum += A[i] * B[i];
    }

    *sdot = sum;
}

static void initialize_vectors(float* A, float* B, size_t n) {
    
    uint32_t state = 0x12345678u;

    for (size_t i = 0; i < n; i++) {
        state = state * 1664525u + 1013904223u;
        A[i] = (float)(state >> 8) * (1.0f / 16777216.0f);

        state = state * 1664525u + 1013904223u;
        B[i] = (float)(state >> 8) * (1.0f / 16777216.0f);
    }
}

static double time_c_kernel(
    const float* A,
    const float* B,
    int n,
    float* result,
    LARGE_INTEGER frequency
) {
    
    LARGE_INTEGER start, end;

    QueryPerformanceCounter(&start);
    dot_product_c(A, B, n, result);
    QueryPerformanceCounter(&end);

    return 1000.0 * (double)(end.QuadPart - start.QuadPart)
        / (double)frequency.QuadPart;
}

static double time_asm_kernel(
    const float* A,
    const float* B,
    int n,
    float* result,
    LARGE_INTEGER frequency
) {
    
    LARGE_INTEGER start, end;

    QueryPerformanceCounter(&start);
    dot_product_asm(A, B, n, result);
    QueryPerformanceCounter(&end);

    return 1000.0 * (double)(end.QuadPart - start.QuadPart)
        / (double)frequency.QuadPart;
}

static int run_benchmark(int n, LARGE_INTEGER frequency) {

    size_t bytes = (size_t)n * sizeof(float);

    float* A = (float*)malloc(bytes);
    float* B = (float*)malloc(bytes);

    if (A == NULL || B == NULL) {
        printf("Unable to allocate memory for n = %d.\n", n);
        free(A);
        free(B);
        return 0;
    }

    initialize_vectors(A, B, (size_t)n);

    float c_results[REPEAT_COUNT];
    float asm_results[REPEAT_COUNT];

    double c_total = 0.0;
    double asm_total = 0.0;

    float warmup_c, warmup_asm;

    /* Do some warm up executions. Will be excluded from timing. */
    dot_product_c(A, B, n, &warmup_c);
    dot_product_asm(A, B, n, &warmup_asm);

    benchmark_sink = warmup_c + warmup_asm;

    /* Alternate execution order to reduce order bias. */
    for (int i = 0; i < REPEAT_COUNT; i++) {

        if (i % 2 == 0) {
            c_total += time_c_kernel(
                A, B, n, &c_results[i], frequency
            );

            asm_total += time_asm_kernel(
                A, B, n, &asm_results[i], frequency
            );
        }
        else {
            asm_total += time_asm_kernel(
                A, B, n, &asm_results[i], frequency
            );

            c_total += time_c_kernel(
                A, B, n, &c_results[i], frequency
            );
        }
    }

    /* Consume all results outside the timed regions. */
    float checksum = 0.0f;

    for (int i = 0; i < REPEAT_COUNT; i++) {
        checksum += c_results[i] + asm_results[i];
    }

    benchmark_sink = checksum;

    float c_result = c_results[REPEAT_COUNT - 1];
    float asm_result = asm_results[REPEAT_COUNT - 1];

    double c_average = c_total / REPEAT_COUNT;
    double asm_average = asm_total / REPEAT_COUNT;

    float difference = fabsf(c_result - asm_result);
    float tolerance = 1.0e-4f + 1.0e-5f * fabsf(c_result);

    printf("\n========================================\n");
    printf("Vector Size: %d\n", n);
    printf("========================================\n");

    printf("C Result:       %.9g\n", c_result);
    printf("Assembly Result: %.9g\n", asm_result);

    printf("Difference:     %.9g\n", difference);
    printf("Tolerance:      %.9g\n", tolerance);

    printf("Correctness:    %s\n",
        difference <= tolerance ? "PASS" : "FAIL"
    );

    printf("\nAverage Execution Time (%d runs):\n", REPEAT_COUNT);
    printf("C Kernel:       %.6f ms\n", c_average);
    printf("Assembly Kernel: %.6f ms\n", asm_average);

    free(A);
    free(B);

    return 1;
}

int main(void) {

    LARGE_INTEGER frequency;

    if (!QueryPerformanceFrequency(&frequency)) {
        printf("High-resolution timer unavailable.\n");
        return 1;
    }

    if (sizeof(void*) != 8) {
        printf("Please build this project using the x64 platform.\n");
        return 1;
    }

    const int sizes[] = {
        1 << 20,
        1 << 24,
        1 << 30
    };

    int count = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < count; i++) {
        if (!run_benchmark(sizes[i], frequency)) {
            printf("Benchmark stopped because memory allocation failed.\n");
            printf("Consider reducing the largest vector size to 2^29 or 2^28.\n");
            return 1;
        }
    }

    return 0;
}