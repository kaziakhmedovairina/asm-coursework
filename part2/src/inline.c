#include "lab.h"

#include <stddef.h>
#include <stdint.h>

#define CHUNK_PAIRS 2048

static int validate_common(const LabArgs *args) {
    if (args == NULL || args->tag != LAB_TAG) {
        return LAB_EBADARG;
    }

    if (args->n > SIZE_MAX / 8) {
        return LAB_EOVERFLOW;
    }

    return LAB_OK;
}

LabResult lab_interleave_inline(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
) {
    int status = validate_common(args);

    if (status != LAB_OK) {
        return (LabResult){status, 0};
    }

    const size_t n = args->n;

    if (n > 0 &&
        (args->a == NULL || args->b == NULL || args->c == NULL)) {
        return (LabResult){LAB_EBADARG, 0};
    }

    for (size_t i = 0; i < n; ++i) {
        int32_t value_a;
        int32_t value_b;

        __asm__ volatile (
            "movl %2, %0\n\t"
            "movl %3, %1"
            : "=&r" (value_a),
              "=&r" (value_b)
            : "m" (args->a[i]),
              "m" (args->b[i])
        );

        args->c[2 * i] = value_a;
        args->c[2 * i + 1] = value_b;

        if (callback != NULL &&
            ((i + 1) % CHUNK_PAIRS == 0 || i + 1 == n)) {
            callback(2 * (i + 1), ctx);
        }
    }

    if (n == 0 && callback != NULL) {
        callback(0, ctx);
    }

    return (LabResult){LAB_OK, 2 * n};
}

LabResult lab_split_inline(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
) {
    int status = validate_common(args);

    if (status != LAB_OK) {
        return (LabResult){status, 0};
    }

    const size_t n = args->n;

    if (n > 0 &&
        (args->c == NULL ||
         args->out_a == NULL ||
         args->out_b == NULL)) {
        return (LabResult){LAB_EBADARG, 0};
    }

    for (size_t i = 0; i < n; ++i) {
        int32_t value_a;
        int32_t value_b;

        __asm__ volatile (
            "movl %2, %0\n\t"
            "movl %3, %1"
            : "=&r" (value_a),
              "=&r" (value_b)
            : "m" (args->c[2 * i]),
              "m" (args->c[2 * i + 1])
        );

        args->out_a[i] = value_a;
        args->out_b[i] = value_b;

        if (callback != NULL &&
            ((i + 1) % CHUNK_PAIRS == 0 || i + 1 == n)) {
            callback(2 * (i + 1), ctx);
        }
    }

    if (n == 0 && callback != NULL) {
        callback(0, ctx);
    }

    return (LabResult){LAB_OK, 2 * n};
}
