/**
 * @file mvec_impl.c
 * @brief Implementation of libmvec vector math functions for cross-compilation
 * 
 * Provides implementations for ARM NEON vector math functions declared in
 * bits/math-vector.h but not available in the cross-compilation toolchain.
 * 
 * These are scalar fallback implementations that work correctly but without
 * SIMD optimization. For production use, link with actual libmvec.
 */

#include <math.h>

#if defined(__aarch64__) || defined(__ARM_ARCH_ISA_A64)

/* Match the sysroot's own vector types so these definitions agree with the
 * _ZGV* declarations in newer glibc math-vector.h on Linux toolchains. Older
 * stub headers (glibc 2.17 / 2.28) do not declare __f32x4_t, so use the
 * compiler's built-in vector types / an ABI-compatible fallback there. */
#if defined(__clang__)
typedef float mvec_f32x4_t __attribute__((neon_vector_type(4)));
typedef double mvec_f64x2_t __attribute__((neon_vector_type(2)));
#elif (__GNUC__ >= 9)
typedef __Float32x4_t mvec_f32x4_t;
typedef __Float64x2_t mvec_f64x2_t;
#else
typedef float mvec_f32x4_t __attribute__((vector_size(16)));
typedef double mvec_f64x2_t __attribute__((vector_size(16)));
#endif

// Single precision (float) vector functions - 4 elements
__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_acosf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = acosf(px[0]);
    pr[1] = acosf(px[1]);
    pr[2] = acosf(px[2]);
    pr[3] = acosf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_asinf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = asinf(px[0]);
    pr[1] = asinf(px[1]);
    pr[2] = asinf(px[2]);
    pr[3] = asinf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_atanf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = atanf(px[0]);
    pr[1] = atanf(px[1]);
    pr[2] = atanf(px[2]);
    pr[3] = atanf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_cosf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = cosf(px[0]);
    pr[1] = cosf(px[1]);
    pr[2] = cosf(px[2]);
    pr[3] = cosf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_expf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = expf(px[0]);
    pr[1] = expf(px[1]);
    pr[2] = expf(px[2]);
    pr[3] = expf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_logf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = logf(px[0]);
    pr[1] = logf(px[1]);
    pr[2] = logf(px[2]);
    pr[3] = logf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_sinf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = sinf(px[0]);
    pr[1] = sinf(px[1]);
    pr[2] = sinf(px[2]);
    pr[3] = sinf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4v_tanf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = tanf(px[0]);
    pr[1] = tanf(px[1]);
    pr[2] = tanf(px[2]);
    pr[3] = tanf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__))
mvec_f32x4_t _ZGVnN4vv_atan2f(mvec_f32x4_t x, mvec_f32x4_t y) {
    float *px = (float*)&x;
    float *py = (float*)&y;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = atan2f(px[0], py[0]);
    pr[1] = atan2f(px[1], py[1]);
    pr[2] = atan2f(px[2], py[2]);
    pr[3] = atan2f(px[3], py[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_erfcf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = erfcf(px[0]);
    pr[1] = erfcf(px[1]);
    pr[2] = erfcf(px[2]);
    pr[3] = erfcf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_erff(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = erff(px[0]);
    pr[1] = erff(px[1]);
    pr[2] = erff(px[2]);
    pr[3] = erff(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_coshf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = coshf(px[0]);
    pr[1] = coshf(px[1]);
    pr[2] = coshf(px[2]);
    pr[3] = coshf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_atanhf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = atanhf(px[0]);
    pr[1] = atanhf(px[1]);
    pr[2] = atanhf(px[2]);
    pr[3] = atanhf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_asinhf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = asinhf(px[0]);
    pr[1] = asinhf(px[1]);
    pr[2] = asinhf(px[2]);
    pr[3] = asinhf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_sinhf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = sinhf(px[0]);
    pr[1] = sinhf(px[1]);
    pr[2] = sinhf(px[2]);
    pr[3] = sinhf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4v_acoshf(mvec_f32x4_t x) {
    float *px = (float*)&x;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = acoshf(px[0]);
    pr[1] = acoshf(px[1]);
    pr[2] = acoshf(px[2]);
    pr[3] = acoshf(px[3]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f32x4_t _ZGVnN4vv_powf(mvec_f32x4_t x, mvec_f32x4_t y) {
    float *px = (float*)&x;
    float *py = (float*)&y;
    mvec_f32x4_t result;
    float *pr = (float*)&result;
    pr[0] = powf(px[0], py[0]);
    pr[1] = powf(px[1], py[1]);
    pr[2] = powf(px[2], py[2]);
    pr[3] = powf(px[3], py[3]);
    return result;
}

// Double precision (double) vector functions - 2 elements
__attribute__((__aarch64_vector_pcs__))
mvec_f64x2_t _ZGVnN2v_log(mvec_f64x2_t x) {
    double *px = (double*)&x;
    mvec_f64x2_t result;
    double *pr = (double*)&result;
    pr[0] = log(px[0]);
    pr[1] = log(px[1]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f64x2_t _ZGVnN2v_erf(mvec_f64x2_t x) {
    double *px = (double*)&x;
    mvec_f64x2_t result;
    double *pr = (double*)&result;
    pr[0] = erf(px[0]);
    pr[1] = erf(px[1]);
    return result;
}

__attribute__((__aarch64_vector_pcs__)) 
mvec_f64x2_t _ZGVnN2vv_pow(mvec_f64x2_t x, mvec_f64x2_t y) {
    double *px = (double*)&x;
    double *py = (double*)&y;
    mvec_f64x2_t result;
    double *pr = (double*)&result;
    pr[0] = pow(px[0], py[0]);
    pr[1] = pow(px[1], py[1]);
    return result;
}

#endif // __aarch64__ || __ARM_ARCH_ISA_A64
