#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

typedef LabResult (*TestFn)(
    const LabArgs *, ProgressCallback, void *
);

static int check_null_pointers(
    const char *name,
    TestFn interleave,
    TestFn split
) {
    LabArgs args = {
        .tag = LAB_TAG,
        .n = 1,
        .a = NULL,
        .b = NULL,
        .c = NULL,
        .out_a = NULL,
        .out_b = NULL
    };

    LabResult r1 = interleave(&args, NULL, NULL);
    LabResult r2 = split(&args, NULL, NULL);

    if (r1.status != LAB_EBADARG ||
        r2.status != LAB_EBADARG) {
        fprintf(stderr, "FAIL: %s null pointers\n", name);
        return 1;
    }

    printf("PASS: %s null pointers\n", name);
    return 0;
}

static int check_overflow(
    const char *name,
    TestFn interleave,
    TestFn split
) {
    LabArgs args = {
        .tag = LAB_TAG,
        .n = SIZE_MAX / 8 + 1,
        .a = NULL,
        .b = NULL,
        .c = NULL,
        .out_a = NULL,
        .out_b = NULL
    };

    LabResult r1 = interleave(&args, NULL, NULL);
    LabResult r2 = split(&args, NULL, NULL);

    if (r1.status != LAB_EOVERFLOW ||
        r2.status != LAB_EOVERFLOW) {
        fprintf(stderr, "FAIL: %s overflow\n", name);
        return 1;
    }

    printf("PASS: %s overflow\n", name);
    return 0;
}

int main(void) {
    int failures = 0;

    failures += check_null_pointers(
        "C reference", lab_interleave_c, lab_split_c
    );

    failures += check_null_pointers(
        "inline assembly", lab_interleave_inline,
        lab_split_inline
    );

    failures += check_null_pointers(
        "separate assembly", lab_interleave_asm,
        lab_split_asm
    );

    failures += check_overflow(
        "C reference", lab_interleave_c, lab_split_c
    );

    failures += check_overflow(
        "inline assembly", lab_interleave_inline,
        lab_split_inline
    );

    failures += check_overflow(
        "separate assembly", lab_interleave_asm,
        lab_split_asm
    );

    if (failures != 0) {
        fprintf(stderr, "FAILED: %d test(s)\n", failures);
        return 1;
    }

    printf("All error tests passed.\n");
    return 0;
}
