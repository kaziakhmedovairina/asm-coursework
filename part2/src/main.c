#include "lab.h"
#include "random.h"

#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

typedef enum {
    IMPL_ASM,
    IMPL_INLINE,
    IMPL_REFERENCE
} Implementation;

static void usage(const char *program) {
    fprintf(stderr,
        "Usage: %s [options]\n"
        "  --seed N       Random seed (default: current time)\n"
        "  --n N          Number of elements in each input array\n"
        "  --min N        Minimum random value (default: -100)\n"
        "  --max N        Maximum random value (default: 100)\n"
        "  --impl NAME    asm, inline, or reference (default: asm)\n"
        "  --quiet        Do not print array contents\n"
        "  --help         Show this help\n",
        program
    );
}

static bool parse_u64(const char *text, uint64_t *value) {
    char *end = NULL;
    unsigned long long parsed;

    if (text == NULL || *text == '\0' || *text == '-') {
        return false;
    }

    errno = 0;
    parsed = strtoull(text, &end, 10);

    if (errno == ERANGE || end == text || *end != '\0') {
        return false;
    }

    *value = (uint64_t)parsed;
    return true;
}

static bool parse_i32(const char *text, int32_t *value) {
    char *end = NULL;
    long long parsed;

    if (text == NULL || *text == '\0') {
        return false;
    }

    errno = 0;
    parsed = strtoll(text, &end, 10);

    if (errno == ERANGE || end == text || *end != '\0' ||
        parsed < INT32_MIN || parsed > INT32_MAX) {
        return false;
    }

    *value = (int32_t)parsed;
    return true;
}

static void print_array(const char *name, const int32_t *array, size_t n) {
    printf("%s: [", name);

    for (size_t i = 0; i < n; ++i) {
        printf("%s%" PRId32, i == 0 ? "" : ", ", array[i]);
    }

    puts("]");
}

static void progress_callback(size_t done, void *ctx) {
    (void)ctx;
    fprintf(stderr, "\rProcessed: %zu elements", done);
    fflush(stderr);
}

int main(int argc, char **argv) {
    uint64_t seed = 0;
    bool seed_provided = false;
    uint64_t n_arg = 16;
    int32_t min_value = -100;
    int32_t max_value = 100;
    bool quiet = false;
    Implementation implementation = IMPL_ASM;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else if (strcmp(argv[i], "--seed") == 0 ||
                   strcmp(argv[i], "--n") == 0 ||
                   strcmp(argv[i], "--min") == 0 ||
                   strcmp(argv[i], "--max") == 0 ||
                   strcmp(argv[i], "--impl") == 0) {
            const char *option = argv[i];

            if (i + 1 >= argc) {
                fprintf(stderr, "Error: missing value for %s\n", option);
                usage(argv[0]);
                return 2;
            }

            const char *value = argv[++i];

            if (strcmp(option, "--seed") == 0) {
                if (!parse_u64(value, &seed)) {
                    fprintf(stderr, "Error: invalid seed: %s\n", value);
                    return 2;
                }
                seed_provided = true;
            } else if (strcmp(option, "--n") == 0) {
                if (!parse_u64(value, &n_arg) || n_arg > SIZE_MAX) {
                    fprintf(stderr, "Error: invalid array size: %s\n", value);
                    return 2;
                }
            } else if (strcmp(option, "--min") == 0) {
                if (!parse_i32(value, &min_value)) {
                    fprintf(stderr, "Error: invalid minimum value: %s\n", value);
                    return 2;
                }
            } else if (strcmp(option, "--max") == 0) {
                if (!parse_i32(value, &max_value)) {
                    fprintf(stderr, "Error: invalid maximum value: %s\n", value);
                    return 2;
                }
            } else if (strcmp(option, "--impl") == 0) {
                if (strcmp(value, "asm") == 0) {
                    implementation = IMPL_ASM;
                } else if (strcmp(value, "inline") == 0) {
                    implementation = IMPL_INLINE;
                } else if (strcmp(value, "reference") == 0) {
                    implementation = IMPL_REFERENCE;
                } else {
                    fprintf(stderr, "Error: unknown implementation: %s\n", value);
                    return 2;
                }
            }
        } else {
            fprintf(stderr, "Error: unknown option: %s\n", argv[i]);
            usage(argv[0]);
            return 2;
        }
    }

    if (min_value > max_value) {
        fprintf(stderr, "Error: --min must not exceed --max\n");
        return 2;
    }

    if (n_arg > SIZE_MAX / (2 * sizeof(int32_t))) {
        fprintf(stderr, "Error: array size is too large\n");
        return 2;
    }

    size_t n = (size_t)n_arg;

    if (!seed_provided) {
        seed = (uint64_t)time(NULL);
    }

    printf("Seed: %" PRIu64 "\n", seed);
    printf("Array size: %zu\n", n);
    printf("Value range: %" PRId32 " .. %" PRId32 "\n",
           min_value, max_value);

    uint64_t rng_state = seed;

    int32_t *a = NULL;
    int32_t *b = NULL;
    int32_t *c = NULL;
    int32_t *out_a = NULL;
    int32_t *out_b = NULL;

    if (n > 0) {
        a = malloc(n * sizeof(*a));
        b = malloc(n * sizeof(*b));
        c = malloc(2 * n * sizeof(*c));
        out_a = malloc(n * sizeof(*out_a));
        out_b = malloc(n * sizeof(*out_b));

        if (a == NULL || b == NULL || c == NULL ||
            out_a == NULL || out_b == NULL) {
            fprintf(stderr, "Error: memory allocation failed\n");
            free(a);
            free(b);
            free(c);
            free(out_a);
            free(out_b);
            return 1;
        }
    }

    for (size_t i = 0; i < n; ++i) {
        a[i] = random_int32_range(&rng_state, min_value, max_value);
        b[i] = random_int32_range(&rng_state, min_value, max_value);
    }

    LabArgs args = {
        .tag = LAB_TAG,
        .n = n,
        .a = a,
        .b = b,
        .c = c,
        .out_a = out_a,
        .out_b = out_b
    };

    LabResult interleave_result;
    LabResult split_result;

    if (implementation == IMPL_ASM) {
        interleave_result = lab_interleave_asm(&args, progress_callback, NULL);
    } else if (implementation == IMPL_INLINE) {
        interleave_result = lab_interleave_inline(&args, progress_callback, NULL);
    } else {
        interleave_result = lab_interleave_c(&args, progress_callback, NULL);
    }

    if (interleave_result.status != LAB_OK) {
        fprintf(stderr, "\nError: interleave failed with status %d\n",
                interleave_result.status);
        free(a);
        free(b);
        free(c);
        free(out_a);
        free(out_b);
        return 1;
    }

    if (implementation == IMPL_ASM) {
        split_result = lab_split_asm(&args, progress_callback, NULL);
    } else if (implementation == IMPL_INLINE) {
        split_result = lab_split_inline(&args, progress_callback, NULL);
    } else {
        split_result = lab_split_c(&args, progress_callback, NULL);
    }

    if (split_result.status != LAB_OK) {
        fprintf(stderr, "\nError: split failed with status %d\n",
                split_result.status);
        free(a);
        free(b);
        free(c);
        free(out_a);
        free(out_b);
        return 1;
    }

    bool correct = true;

    for (size_t i = 0; i < n; ++i) {
        if (out_a[i] != a[i] || out_b[i] != b[i]) {
            correct = false;
            break;
        }
    }

    fprintf(stderr, "\n");
    printf("Implementation: %s\n",
           implementation == IMPL_ASM ? "asm" :
           implementation == IMPL_INLINE ? "inline" : "reference");
    printf("Interleave processed: %zu\n", interleave_result.processed);
    printf("Split processed: %zu\n", split_result.processed);
    printf("Round-trip verification: %s\n", correct ? "PASS" : "FAIL");

    if (!quiet) {
        print_array("A", a, n);
        print_array("B", b, n);
        print_array("C", c, 2 * n);
        print_array("Recovered A", out_a, n);
        print_array("Recovered B", out_b, n);
    }

    free(a);
    free(b);
    free(c);
    free(out_a);
    free(out_b);

    return correct ? 0 : 1;
}
