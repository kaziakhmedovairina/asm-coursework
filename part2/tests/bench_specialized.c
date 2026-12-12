#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef void (*InterleaveFn)(const void *, const void *, void *, size_t);

extern void interleave_size_1(const void *, const void *, void *, size_t);
extern void interleave_size_2(const void *, const void *, void *, size_t);
extern void interleave_size_4(const void *, const void *, void *, size_t);
extern void interleave_size_8(const void *, const void *, void *, size_t);
extern void interleave_generic(const void *, const void *, void *, size_t, size_t);

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static void bench(size_t width, InterleaveFn specialized) {
    const size_t n = 200000;
    const int repetitions = 20;
    uint8_t *a = malloc(n * width);
    uint8_t *b = malloc(n * width);
    uint8_t *c = malloc(2 * n * width);

    if (!a || !b || !c) {
        perror("malloc");
        exit(1);
    }

    for (size_t i = 0; i < n * width; ++i) {
        a[i] = (uint8_t)(i * 17 + 3);
        b[i] = (uint8_t)(i * 29 + 7);
    }

    volatile uint8_t checksum = 0;

    for (int i = 0; i < 3; ++i) {
        specialized(a, b, c, n);
        interleave_generic(a, b, c, n, width);
    }

    double start = now();
    for (int i = 0; i < repetitions; ++i) {
        specialized(a, b, c, n);
        checksum ^= c[i % (2 * n * width)];
    }
    double specialized_time = (now() - start) / repetitions;

    start = now();
    for (int i = 0; i < repetitions; ++i) {
        interleave_generic(a, b, c, n, width);
        checksum ^= c[i % (2 * n * width)];
    }
    double generic_time = (now() - start) / repetitions;

    printf("width=%zu: specialized=%.6f ms, generic=%.6f ms, checksum=%u\n",
           width, specialized_time * 1000, generic_time * 1000,
           (unsigned)checksum);

    free(a);
    free(b);
    free(c);
}

int main(void) {
    bench(1, interleave_size_1);
    bench(2, interleave_size_2);
    bench(4, interleave_size_4);
    bench(8, interleave_size_8);
    return 0;
}
