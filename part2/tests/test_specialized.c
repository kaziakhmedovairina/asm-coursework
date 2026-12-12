#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef void (*InterleaveFn)(
    const void *, const void *, void *, size_t
);

extern void interleave_size_1(const void *, const void *, void *, size_t);
extern void interleave_size_2(const void *, const void *, void *, size_t);
extern void interleave_size_4(const void *, const void *, void *, size_t);
extern void interleave_size_8(const void *, const void *, void *, size_t);
extern void interleave_generic(
    const void *, const void *, void *, size_t, size_t
);

static int test_size(
    size_t width,
    InterleaveFn specialized
) {
    const size_t n = 257;
    uint8_t a[257 * 8];
    uint8_t b[257 * 8];
    uint8_t expected[257 * 16];
    uint8_t actual[257 * 16];
    uint8_t generic[257 * 16];

    for (size_t i = 0; i < n * width; ++i) {
        a[i] = (uint8_t)(i * 17 + 3);
        b[i] = (uint8_t)(i * 29 + 7);
    }

    for (size_t i = 0; i < n; ++i) {
        memcpy(expected + 2 * i * width, a + i * width, width);
        memcpy(expected + (2 * i + 1) * width, b + i * width, width);
    }

    memset(actual, 0, sizeof(actual));
    memset(generic, 0, sizeof(generic));

    specialized(a, b, actual, n);
    interleave_generic(a, b, generic, n, width);

    if (memcmp(expected, actual, 2 * n * width) != 0) {
        printf("FAIL: specialized width %zu\n", width);
        return 0;
    }

    if (memcmp(expected, generic, 2 * n * width) != 0) {
        printf("FAIL: generic width %zu\n", width);
        return 0;
    }

    printf("PASS: element width %zu bytes\n", width);
    return 1;
}

int main(void) {
    int ok = 1;

    ok &= test_size(1, interleave_size_1);
    ok &= test_size(2, interleave_size_2);
    ok &= test_size(4, interleave_size_4);
    ok &= test_size(8, interleave_size_8);

    if (ok) {
        puts("All specialized and generic tests passed.");
        return 0;
    }

    return 1;
}
