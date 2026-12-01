#ifndef DOT_PRODUCT_H
#define DOT_PRODUCT_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * C kernel: computes the dot product of vectors A and B of length n
 * and stores the result in memory location *sdot.
 */
void dot_product_c(int n, const double* A, const double* B, double* sdot);

/**
 * x86-64 assembly kernel: computes the dot product of vectors A and B
 * of length n using scalar SIMD registers and instructions, and stores
 * the result in memory location *sdot.
 */
void dot_product_asm(int n, const double* A, const double* B, double* sdot);

#ifdef __cplusplus
}
#endif

#endif // DOT_PRODUCT_H
