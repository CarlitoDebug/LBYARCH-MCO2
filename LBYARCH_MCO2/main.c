#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "dot_product.h"

#define NUM_RUNS 20
#define EPSILON  1e-6

static double get_time_seconds(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) / (double)freq.QuadPart;
}

static void init_vectors(int n, double* A, double* B) {
    for (int i = 0; i < n; i++) {
        A[i] = (double)rand() / (double)RAND_MAX;
        B[i] = (double)rand() / (double)RAND_MAX;
    }
}

static int check_correctness(double expected, double actual) {
    double diff = fabs(expected - actual);
    double scale = fmax(1.0, fabs(expected));
    return diff <= EPSILON * scale;
}

static void run_benchmark(int n, LARGE_INTEGER freq) {
    size_t bytes = (size_t)n * sizeof(double);
    double* A = (double*)malloc(bytes);
    double* B = (double*)malloc(bytes);

    if (A == NULL || B == NULL) {
        printf("Memory allocation failed for n = %d (%.2f GiB required for A and B).\n",
               n, (2.0 * (double)bytes) / (1024.0 * 1024.0 * 1024.0));
        free(A);
        free(B);
        return;
    }

    printf("============================================================\n");
    printf("Vector Size n = %d (2^%.0f), Memory = %.2f MiB\n",
           n, log2((double)n), (2.0 * (double)bytes) / (1024.0 * 1024.0));
    printf("Initializing vectors with random double-precision values...\n");
    init_vectors(n, A, B);

    double sdot_c = 0.0;
    double sdot_asm = 0.0;
    double total_time_c = 0.0;
    double total_time_asm = 0.0;
    LARGE_INTEGER start, end;

    // Benchmark C Kernel (20 runs, timing kernel only)
    for (int run = 0; run < NUM_RUNS; run++) {
        QueryPerformanceCounter(&start);
        dot_product_c(n, A, B, &sdot_c);
        QueryPerformanceCounter(&end);
        total_time_c += get_time_seconds(start, end, freq);
    }

    // Benchmark x86-64 Assembly Kernel (20 runs, timing kernel only)
    for (int run = 0; run < NUM_RUNS; run++) {
        QueryPerformanceCounter(&start);
        dot_product_asm(n, A, B, &sdot_asm);
        QueryPerformanceCounter(&end);
        total_time_asm += get_time_seconds(start, end, freq);
    }

    double avg_time_c_ms = (total_time_c / NUM_RUNS) * 1000.0;
    double avg_time_asm_ms = (total_time_asm / NUM_RUNS) * 1000.0;

    printf("\n[C Kernel Output]\n");
    printf("  sdot = %.6f\n", sdot_c);
    printf("  Average Execution Time (%d runs): %.6f ms (%.6f s)\n",
           NUM_RUNS, avg_time_c_ms, avg_time_c_ms / 1000.0);

    printf("\n[x86-64 Assembly Kernel Output]\n");
    printf("  sdot = %.6f\n", sdot_asm);
    printf("  Average Execution Time (%d runs): %.6f ms (%.6f s)\n",
           NUM_RUNS, avg_time_asm_ms, avg_time_asm_ms / 1000.0);

    printf("\n[Correctness Check]\n");
    if (check_correctness(sdot_c, sdot_asm)) {
        printf("  Status: PASS - The x86-64 kernel output is correct (matches C answer key).\n");
    } else {
        printf("  Status: FAIL - Mismatch! C = %.6f, x86-64 = %.6f\n", sdot_c, sdot_asm);
    }
    printf("============================================================\n\n");

    free(A);
    free(B);
}

int main(void) {
#ifdef _DEBUG
    printf("Build Mode: DEBUG\n");
#else
    printf("Build Mode: RELEASE\n");
#endif
    printf("Dot Product Benchmark: C vs x86-64 Scalar SIMD\n");
    printf("Runs per kernel: %d\n\n", NUM_RUNS);

    srand(42);

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    // Vector sizes: 2^20, 2^24, and 2^28 (reduced from 2^30 to fit within system RAM)
    int sizes[] = { 1 << 20, 1 << 24, 1 << 28 };
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    for (int i = 0; i < num_sizes; i++) {
        run_benchmark(sizes[i], freq);
    }

    return 0;
}
