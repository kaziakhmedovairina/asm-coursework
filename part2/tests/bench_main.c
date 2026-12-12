#define _POSIX_C_SOURCE 200809L
#include "lab.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define TRIALS 7

typedef LabResult (*Impl)(const LabArgs *, ProgressCallback, void *);

typedef struct {
    const char *name;
    Impl interleave;
    Impl split;
} Implementation;

static volatile uint64_t checksum;

static double now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1000000.0;
}

static int compare_double(const void *a, const void *b)
{
    double x = *(const double *)a;
    double y = *(const double *)b;
    return (x > y) - (x < y);
}

static int run_pair(const Implementation *impl, LabArgs *args)
{
    LabResult r1 = impl->interleave(args, NULL, NULL);
    LabResult r2 = impl->split(args, NULL, NULL);

    if (r1.status != LAB_OK || r2.status != LAB_OK)
        return 0;

    checksum += (uint32_t)args->out_a[args->n - 1];
    return memcmp(args->a, args->out_a, args->n * sizeof(int32_t)) == 0 &&
           memcmp(args->b, args->out_b, args->n * sizeof(int32_t)) == 0;
}

static void benchmark(size_t n, int repetitions,
                      const Implementation *impls, size_t count)
{
    int32_t *a = malloc(n * sizeof(int32_t));
    int32_t *b = malloc(n * sizeof(int32_t));
    int32_t *c = malloc(2 * n * sizeof(int32_t));
    int32_t *out_a = malloc(n * sizeof(int32_t));
    int32_t *out_b = malloc(n * sizeof(int32_t));

    if (!a || !b || !c || !out_a || !out_b) {
        fprintf(stderr, "Allocation failed for n=%zu\n", n);
        exit(1);
    }

    for (size_t i = 0; i < n; ++i) {
        a[i] = (int32_t)(i * 17u + 31u);
        b[i] = (int32_t)(i * 29u + 47u);
    }

    LabArgs args = {
        .tag = LAB_TAG, .n = n,
        .a = a, .b = b, .c = c,
        .out_a = out_a, .out_b = out_b
    };

    printf("\nn=%zu, repetitions=%d\n", n, repetitions);

    for (size_t k = 0; k < count; ++k) {
        double times[TRIALS];

        for (int w = 0; w < 2; ++w) {
            if (!run_pair(&impls[k], &args)) {
                fprintf(stderr, "Warmup failed: %s\n", impls[k].name);
                exit(1);
            }
        }

        for (int t = 0; t < TRIALS; ++t) {
            double start = now_ms();

            for (int r = 0; r < repetitions; ++r) {
                if (!run_pair(&impls[k], &args)) {
                    fprintf(stderr, "Test failed: %s\n", impls[k].name);
                    exit(1);
                }
            }

            times[t] = (now_ms() - start) / repetitions;
        }

        qsort(times, TRIALS, sizeof(double), compare_double);

        printf("  %-10s median=%9.4f ms  min=%9.4f  max=%9.4f\n",
               impls[k].name, times[TRIALS / 2],
               times[0], times[TRIALS - 1]);
    }

    free(a);
    free(b);
    free(c);
    free(out_a);
    free(out_b);
}

int main(void)
{
    const Implementation impls[] = {
        {"C", lab_interleave_c, lab_split_c},
        {"inline", lab_interleave_inline, lab_split_inline},
        {"ASM", lab_interleave_asm, lab_split_asm}
    };

    benchmark(16384, 100, impls, 3);
    benchmark(262144, 10, impls, 3);
    benchmark(1048576, 3, impls, 3);

    printf("\nChecksum: %llu\n", (unsigned long long)checksum);
    return 0;
}
