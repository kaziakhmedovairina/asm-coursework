#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    size_t last_done;
    size_t calls;
    int failed;
} CallbackState;

void hostile_callback(size_t done, void *ctx);

int main(void) {
    const size_t n = 10000;

    int32_t *a = malloc(n * sizeof(int32_t));
    int32_t *b = malloc(n * sizeof(int32_t));
    int32_t *c = malloc(2 * n * sizeof(int32_t));

    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "Allocation failed\n");
        free(a);
        free(b);
        free(c);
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
        &args, hostile_callback, &state
    );

    int failed = 0;

    if (result.status != LAB_OK || result.processed != 2 * n) {
        fprintf(stderr, "FAIL: result\n");
        failed = 1;
    }

    if (state.failed ||
        state.calls == 0 ||
        state.last_done != 2 * n) {
        fprintf(stderr, "FAIL: callback state\n");
        failed = 1;
    }

    for (size_t i = 0; i < n; ++i) {
        if (c[2 * i] != a[i] || c[2 * i + 1] != b[i]) {
            fprintf(stderr, "FAIL: data mismatch at %zu\n", i);
            failed = 1;
            break;
        }
    }

    if (!failed) {
        printf("PASS: hostile callback\n");
        printf("Callback calls: %zu\n", state.calls);
        printf("Last progress: %zu\n", state.last_done);
    }

    free(a);
    free(b);
    free(c);

    return failed ? 1 : 0;
}
