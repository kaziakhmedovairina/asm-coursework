#ifndef LAB_H
#define LAB_H

#include <stddef.h>
#include <stdint.h>

#define LAB_TAG 10

#define LAB_OK        0
#define LAB_EEMPTY    1
#define LAB_EOVERFLOW 2
#define LAB_EBADARG   3

typedef struct {
    uint32_t tag;
    size_t n;
    const int32_t *a;
    const int32_t *b;
    int32_t *c;
    int32_t *out_a;
    int32_t *out_b;
} LabArgs;

typedef struct {
    int status;
    size_t processed;
} LabResult;

typedef void (*ProgressCallback)(size_t done, void *ctx);

LabResult lab_interleave_asm(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

LabResult lab_split_asm(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

LabResult lab_interleave_c(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

LabResult lab_split_c(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

LabResult lab_interleave_inline(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

LabResult lab_split_inline(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

#endif
