#include "lab.h"

#include <stdio.h>
#include <stdint.h>

int abi_check_interleave(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

int abi_check_split(
    const LabArgs *args,
    ProgressCallback callback,
    void *ctx
);

int main(void) {
    const int32_t a[] = {10, 20, 30};
    const int32_t b[] = {1, 2, 3};

    int32_t c[6] = {0};
    int32_t out_a[3] = {0};
    int32_t out_b[3] = {0};

    LabArgs args = {
        .tag = LAB_TAG,
        .n = 3,
        .a = a,
        .b = b,
        .c = c,
        .out_a = out_a,
        .out_b = out_b
    };

    int failed = 0;

    if (abi_check_interleave(&args, NULL, NULL) != 0) {
        printf("FAIL: ABI interleave\n");
        failed = 1;
    } else {
        printf("PASS: ABI interleave\n");
    }

    LabResult result = lab_interleave_asm(&args, NULL, NULL);

    if (result.status != LAB_OK) {
        printf("FAIL: interleave preparation\n");
        return 1;
    }

    if (abi_check_split(&args, NULL, NULL) != 0) {
        printf("FAIL: ABI split\n");
        failed = 1;
    } else {
        printf("PASS: ABI split\n");
    }

    if (failed) {
        printf("ABI tests failed.\n");
        return 1;
    }

    printf("All ABI tests passed.\n");
    return 0;
}
