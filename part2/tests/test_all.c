#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef LabResult (*InterleaveFn)(
    const LabArgs *, ProgressCallback, void *
);

typedef LabResult (*SplitFn)(
    const LabArgs *, ProgressCallback, void *
);

typedef struct {
    size_t last_done;
    size_t calls;
    int failed;
} CallbackState;

static void progress_callback(size_t done, void *ctx) {
    CallbackState *state = ctx;

    if (done < state->last_done || done - state->last_done > 4096) {
        state->failed = 1;
    }

    state->last_done = done;
    state->calls++;
}

static int test_implementation(
    const char *name,
    InterleaveFn interleave,
    SplitFn split
) {
    const size_t n = 5;

    const int32_t a[5] = {10, -20, 30, INT32_MIN, INT32_MAX};
    const int32_t b[5] = {1, 2, -3, INT32_MAX, INT32_MIN};

    const int32_t expected_c[10] = {
        10, 1, -20, 2, 30, -3,
        INT32_MIN, INT32_MAX, INT32_MAX, INT32_MIN
    };

    int32_t c[10] = {0};
    int32_t out_a[5] = {0};
    int32_t out_b[5] = {0};

    LabArgs args = {
        .tag = LAB_TAG,
        .n = n,
        .a = a,
        .b = b,
        .c = c,
        .out_a = out_a,
        .out_b = out_b
    };

    CallbackState callback_state = {0};

    LabResult result = interleave(
        &args, progress_callback, &callback_state
    );

    if (result.status != LAB_OK ||
        result.processed != 2 * n ||
        memcmp(c, expected_c, sizeof(c)) != 0 ||
        callback_state.failed) {
        fprintf(stderr, "FAIL: %s interleave\n", name);
        return 1;
    }

    callback_state = (CallbackState){0};

    result = split(&args, progress_callback, &callback_state);

    if (result.status != LAB_OK ||
        result.processed != 2 * n ||
        memcmp(out_a, a, sizeof(a)) != 0 ||
        memcmp(out_b, b, sizeof(b)) != 0 ||
        callback_state.failed) {
        fprintf(stderr, "FAIL: %s split\n", name);
        return 1;
    }

    printf("PASS: %s\n", name);
    return 0;
}

static int test_empty(
    const char *name,
    InterleaveFn interleave,
    SplitFn split
) {
    LabArgs args = {
        .tag = LAB_TAG,
        .n = 0,
        .a = NULL,
        .b = NULL,
        .c = NULL,
        .out_a = NULL,
        .out_b = NULL
    };

    CallbackState state = {0};

    LabResult result = interleave(&args, progress_callback, &state);

    if (result.status != LAB_OK ||
        result.processed != 0 ||
        state.calls != 1 ||
        state.last_done != 0 ||
        state.failed) {
        fprintf(stderr, "FAIL: %s empty interleave\n", name);
        return 1;
    }

    state = (CallbackState){0};

    result = split(&args, progress_callback, &state);

    if (result.status != LAB_OK ||
        result.processed != 0 ||
        state.calls != 1 ||
        state.last_done != 0 ||
        state.failed) {
        fprintf(stderr, "FAIL: %s empty split\n", name);
        return 1;
    }

    printf("PASS: %s empty arrays\n", name);
    return 0;
}

static int test_bad_tag(
    const char *name,
    InterleaveFn interleave,
    SplitFn split
) {
    LabArgs args = {
        .tag = 999,
        .n = 0,
        .a = NULL,
        .b = NULL,
        .c = NULL,
        .out_a = NULL,
        .out_b = NULL
    };

    LabResult first = interleave(&args, NULL, NULL);
    LabResult second = split(&args, NULL, NULL);

    if (first.status != LAB_EBADARG ||
        second.status != LAB_EBADARG) {
        fprintf(stderr, "FAIL: %s invalid tag\n", name);
        return 1;
    }

    printf("PASS: %s invalid tag\n", name);
    return 0;
}

int main(void) {
    int failures = 0;

    failures += test_implementation(
        "C reference", lab_interleave_c, lab_split_c
    );

    failures += test_implementation(
        "inline assembly", lab_interleave_inline, lab_split_inline
    );

    failures += test_implementation(
        "separate assembly", lab_interleave_asm, lab_split_asm
    );

    failures += test_empty(
        "C reference", lab_interleave_c, lab_split_c
    );

    failures += test_empty(
        "inline assembly", lab_interleave_inline, lab_split_inline
    );

    failures += test_empty(
        "separate assembly", lab_interleave_asm, lab_split_asm
    );

    failures += test_bad_tag(
        "C reference", lab_interleave_c, lab_split_c
    );

    failures += test_bad_tag(
        "inline assembly", lab_interleave_inline, lab_split_inline
    );

    failures += test_bad_tag(
        "separate assembly", lab_interleave_asm, lab_split_asm
    );

    if (failures != 0) {
        fprintf(stderr, "FAILED: %d test(s)\n", failures);
        return 1;
    }

    printf("All implementation tests passed.\n");
    return 0;
}
