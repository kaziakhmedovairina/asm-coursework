#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

uint64_t splitmix64_next(uint64_t *state);
int32_t random_int32(uint64_t *state);

#define TEST_COUNT 100000
#define MAX_N 128

static int test_one(size_t n, uint64_t *seed) {
    int32_t *a = malloc((n ? n : 1) * sizeof(int32_t));
    int32_t *b = malloc((n ? n : 1) * sizeof(int32_t));
    int32_t *c_ref = malloc((n ? 2 * n : 1) * sizeof(int32_t));
    int32_t *c_inline = malloc((n ? 2 * n : 1) * sizeof(int32_t));
    int32_t *c_asm = malloc((n ? 2 * n : 1) * sizeof(int32_t));
    int32_t *out_a = malloc((n ? n : 1) * sizeof(int32_t));
    int32_t *out_b = malloc((n ? n : 1) * sizeof(int32_t));

    if (!a || !b || !c_ref || !c_inline || !c_asm || !out_a || !out_b) {
        fprintf(stderr, "Allocation failed\n");
        goto fail;
    }

    for (size_t i = 0; i < n; ++i) {
        a[i] = random_int32(seed);
        b[i] = random_int32(seed);
    }

    LabArgs args = {
        .tag = LAB_TAG, .n = n,
        .a = a, .b = b, .c = c_ref,
        .out_a = out_a, .out_b = out_b
    };

    LabResult r_ref = lab_interleave_c(&args, NULL, NULL);

    args.c = c_inline;
    LabResult r_inline = lab_interleave_inline(&args, NULL, NULL);

    args.c = c_asm;
    LabResult r_asm = lab_interleave_asm(&args, NULL, NULL);

    size_t count = 2 * n * sizeof(int32_t);

    if (r_ref.status != LAB_OK ||
        r_inline.status != LAB_OK ||
        r_asm.status != LAB_OK ||
        r_ref.processed != 2 * n ||
        r_inline.processed != 2 * n ||
        r_asm.processed != 2 * n ||
        memcmp(c_ref, c_inline, count) != 0 ||
        memcmp(c_ref, c_asm, count) != 0) {
        fprintf(stderr, "FAIL: interleave, n=%zu\n", n);
        goto fail;
    }

    args.c = c_ref;
    LabResult s_ref = lab_split_c(&args, NULL, NULL);

    if (s_ref.status != LAB_OK || s_ref.processed != 2 * n ||
        memcmp(out_a, a, n * sizeof(int32_t)) != 0 ||
        memcmp(out_b, b, n * sizeof(int32_t)) != 0) {
        fprintf(stderr, "FAIL: C reference split, n=%zu\n", n);
        goto fail;
    }

    args.c = c_inline;
    LabResult s_inline = lab_split_inline(&args, NULL, NULL);

    if (s_inline.status != LAB_OK || s_inline.processed != 2 * n ||
        memcmp(out_a, a, n * sizeof(int32_t)) != 0 ||
        memcmp(out_b, b, n * sizeof(int32_t)) != 0) {
        fprintf(stderr, "FAIL: inline assembly split, n=%zu\n", n);
        goto fail;
    }

    args.c = c_asm;
    LabResult s_asm = lab_split_asm(&args, NULL, NULL);

    if (s_asm.status != LAB_OK || s_asm.processed != 2 * n ||
        memcmp(out_a, a, n * sizeof(int32_t)) != 0 ||
        memcmp(out_b, b, n * sizeof(int32_t)) != 0) {
        fprintf(stderr, "FAIL: separate assembly split, n=%zu\n", n);
        goto fail;
    }

    free(a);
    free(b);
    free(c_ref);
    free(c_inline);
    free(c_asm);
    free(out_a);
    free(out_b);
    return 0;

fail:
    free(a);
    free(b);
    free(c_ref);
    free(c_inline);
    free(c_asm);
    free(out_a);
    free(out_b);
    return 1;
}

int main(void) {
    uint64_t seed = UINT64_C(0x123456789ABCDEF0);
    const uint64_t initial_seed = seed;

    for (size_t test = 0; test < TEST_COUNT; ++test) {
        size_t n = splitmix64_next(&seed) % (MAX_N + 1);

        if (test_one(n, &seed) != 0) {
            fprintf(stderr, "Seed: 0x%016llx\n",
                    (unsigned long long)initial_seed);
            fprintf(stderr, "Test number: %zu\n", test);
            return 1;
        }
    }

    printf("PASS: %d randomized tests\n", TEST_COUNT);
    printf("Seed: 0x%016llx\n",
           (unsigned long long)initial_seed);
    return 0;
}
