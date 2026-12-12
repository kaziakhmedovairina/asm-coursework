#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static int check_interleave(void) {
    const int32_t a[] = {10, 20, 30, 40};
    const int32_t b[] = {1, 2, 3, 4};

    int32_t c[8] = {0};

    const int32_t expected[] = {
        10, 1, 20, 2, 30, 3, 40, 4
    };

    LabArgs args = {
        .tag = LAB_TAG,
        .n = 4,
        .a = a,
        .b = b,
        .c = c,
        .out_a = NULL,
        .out_b = NULL
    };

    LabResult result = lab_interleave_c(&args, NULL, NULL);

    if (result.status != LAB_OK ||
        result.processed != 8 ||
        memcmp(c, expected, sizeof(c)) != 0) {
        fprintf(stderr, "FAIL: interleave\n");
        return 1;
    }

    printf("PASS: interleave\n");
    return 0;
}

static int check_split(void) {
    const int32_t c[] = {
        10, 1, 20, 2, 30, 3, 40, 4
    };

    const int32_t expected_a[] = {10, 20, 30, 40};
    const int32_t expected_b[] = {1, 2, 3, 4};

    int32_t a[4] = {0};
    int32_t b[4] = {0};

    LabArgs args = {
        .tag = LAB_TAG,
        .n = 4,
        .a = NULL,
        .b = NULL,
        .c = (int32_t *)c,
        .out_a = a,
        .out_b = b
    };

    LabResult result = lab_split_c(&args, NULL, NULL);

    if (result.status != LAB_OK ||
        result.processed != 8 ||
        memcmp(a, expected_a, sizeof(a)) != 0 ||
        memcmp(b, expected_b, sizeof(b)) != 0) {
        fprintf(stderr, "FAIL: split\n");
        return 1;
    }

    printf("PASS: split\n");
    return 0;
}

int main(void) {
    int failures = 0;

    failures += check_interleave();
    failures += check_split();

    if (failures != 0) {
        fprintf(stderr, "FAILED: %d test(s)\n", failures);
        return 1;
    }

    printf("All reference tests passed.\n");
    return 0;
}
