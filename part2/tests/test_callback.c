#include "lab.h"

#include <stdio.h>
#include <stdint.h>

typedef struct {
    size_t last_done;
    size_t calls;
    int failed;
} CallbackState;

static void progress_callback(size_t done, void *ctx) {
    CallbackState *state = ctx;

    if (done < state->last_done ||
        done - state->last_done > 4096) {
        state->failed = 1;
    }

    state->last_done = done;
    state->calls++;
}

int main(void) {
    const size_t n = 10000;

    int32_t *a = __builtin_malloc(n * sizeof(int32_t));
    int32_t *b = __builtin_malloc(n * sizeof(int32_t));
    int32_t *c = __builtin_malloc(2 * n * sizeof(int32_t));

    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "Allocation failed\n");
        __builtin_free(a);
        __builtin_free(b);
        __builtin_free(c);
        return 1;
    }

    for (size_t i = 0; i < n; ++i) {
        a[i] = (int32_t)i;
        b[i] = -(int32_t)i;
    }

    LabArgs args = {
        .tag = LAB_TAG,
        .n = n,
        .a = a,
        .b = b,
        .c = c,
        .out_a = NULL,
        .out_b = NULL
    };

    CallbackState state = {0};

    LabResult result = lab_interleave_asm(
        &args, progress_callback, &state
    );

    int failed = 0;

    if (result.status != LAB_OK || result.processed != 2 * n) {
        fprintf(stderr, "FAIL: result\n");
        failed = 1;
    }

    if (state.failed || state.calls == 0 ||
        state.last_done != 2 * n) {
        fprintf(stderr, "FAIL: callback sequence\n");
        failed = 1;
    }

    if (!failed) {
        printf("PASS: callback sequence\n");
        printf("Callback calls: %zu\n", state.calls);
        printf("Last progress: %zu\n", state.last_done);
    }

    __builtin_free(a);
    __builtin_free(b);
    __builtin_free(c);

    return failed ? 1 : 0;
}
