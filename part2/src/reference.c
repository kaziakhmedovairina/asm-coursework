#include "lab.h"

#include <stddef.h>
#include <stdint.h>

/*
 * Эталонная реализация перемешивания двух массивов.
 *
 * A = [a0, a1, a2]
 * B = [b0, b1, b2]
 *
 * C = [a0, b0, a1, b1, a2, b2]
 */

LabResult lab_interleave_c(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
) {
    if (args == NULL || args->tag != LAB_TAG) {
        return (LabResult){LAB_EBADARG, 0};
    }

    const size_t n = args->n;

    if (n > SIZE_MAX / 2 ||
        2 * n > SIZE_MAX / sizeof(int32_t)) {
        return (LabResult){LAB_EOVERFLOW, 0};
    }

    if (n > 0 &&
        (args->a == NULL || args->b == NULL || args->c == NULL)) {
        return (LabResult){LAB_EBADARG, 0};
    }

    const size_t chunk = 2048;

    for (size_t i = 0; i < n; ++i) {
        args->c[2 * i] = args->a[i];
        args->c[2 * i + 1] = args->b[i];

        if (callback != NULL &&
            ((i + 1) % chunk == 0 || i + 1 == n)) {
            callback(2 * (i + 1), ctx);
        }
    }

    if (n == 0 && callback != NULL) {
        callback(0, ctx);
    }

    return (LabResult){LAB_OK, 2 * n};
}


/*
 * Эталонная реализация обратного разделения массива.
 *
 * C = [a0, b0, a1, b1, a2, b2]
 *
 * A = [a0, a1, a2]
 * B = [b0, b1, b2]
 */

LabResult lab_split_c(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
) {
    if (args == NULL || args->tag != LAB_TAG) {
        return (LabResult){LAB_EBADARG, 0};
    }

    const size_t n = args->n;

    if (n > SIZE_MAX / 2 ||
        2 * n > SIZE_MAX / sizeof(int32_t)) {
        return (LabResult){LAB_EOVERFLOW, 0};
    }

    if (n > 0 &&
        (args->c == NULL ||
         args->out_a == NULL ||
         args->out_b == NULL)) {
        return (LabResult){LAB_EBADARG, 0};
    }

    const size_t chunk = 2048;

    for (size_t i = 0; i < n; ++i) {
        args->out_a[i] = args->c[2 * i];
        args->out_b[i] = args->c[2 * i + 1];

        if (callback != NULL &&
            ((i + 1) % chunk == 0 || i + 1 == n)) {
            callback(2 * (i + 1), ctx);
        }
    }

    if (n == 0 && callback != NULL) {
        callback(0, ctx);
    }

    return (LabResult){LAB_OK, 2 * n};
}
