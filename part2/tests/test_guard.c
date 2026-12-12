#define _GNU_SOURCE
#include "lab.h"

#include <stdio.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

#define TEST_N 4

typedef struct {
    void *mapping;
    size_t mapping_size;
    int32_t *data;
} Guarded;

typedef LabResult (*InterleaveFn)(const LabArgs *, ProgressCallback, void *);
typedef LabResult (*SplitFn)(const LabArgs *, ProgressCallback, void *);

static int guarded_create(Guarded *g, size_t count, int at_end) {
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size <= 0 || count > (size_t)page_size / sizeof(int32_t))
        return 1;

    size_t page = (size_t)page_size;
    size_t total = 3 * page;

    void *p = mmap(NULL, total, PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED)
        return 1;

    char *middle = (char *)p + page;

    if (mprotect(middle, page, PROT_READ | PROT_WRITE) != 0) {
        munmap(p, total);
        return 1;
    }

    g->mapping = p;
    g->mapping_size = total;
    g->data = at_end
        ? (int32_t *)(middle + page - count * sizeof(int32_t))
        : (int32_t *)middle;

    return 0;
}

static void guarded_destroy(Guarded *g) {
    if (g->mapping)
        munmap(g->mapping, g->mapping_size);
}

static int run_case(InterleaveFn interleave, SplitFn split,
                    const char *name, int at_end) {
    Guarded a = {0}, b = {0}, c = {0}, out_a = {0}, out_b = {0};

    if (guarded_create(&a, TEST_N, at_end) ||
        guarded_create(&b, TEST_N, at_end) ||
        guarded_create(&c, 2 * TEST_N, at_end) ||
        guarded_create(&out_a, TEST_N, at_end) ||
        guarded_create(&out_b, TEST_N, at_end)) {
        fprintf(stderr, "FAIL: cannot allocate guarded memory\n");
        goto fail;
    }

    for (size_t i = 0; i < TEST_N; ++i) {
        a.data[i] = (int32_t)(i * 100 + 1);
        b.data[i] = (int32_t)(i * 100 + 2);
    }

    a.data[0] = INT32_MIN;
    b.data[TEST_N - 1] = INT32_MAX;

    LabArgs args = {
        .tag = LAB_TAG, .n = TEST_N,
        .a = a.data, .b = b.data, .c = c.data,
        .out_a = out_a.data, .out_b = out_b.data
    };

    LabResult r = interleave(&args, NULL, NULL);
    if (r.status != LAB_OK || r.processed != 2 * TEST_N) {
        fprintf(stderr, "FAIL: %s interleave status\n", name);
        goto fail;
    }

    for (size_t i = 0; i < TEST_N; ++i) {
        if (c.data[2 * i] != a.data[i] ||
            c.data[2 * i + 1] != b.data[i]) {
            fprintf(stderr, "FAIL: %s interleave data\n", name);
            goto fail;
        }
    }

    LabResult s = split(&args, NULL, NULL);
    if (s.status != LAB_OK || s.processed != 2 * TEST_N) {
        fprintf(stderr, "FAIL: %s split status\n", name);
        goto fail;
    }

    for (size_t i = 0; i < TEST_N; ++i) {
        if (out_a.data[i] != a.data[i] ||
            out_b.data[i] != b.data[i]) {
            fprintf(stderr, "FAIL: %s split data\n", name);
            goto fail;
        }
    }

    guarded_destroy(&a);
    guarded_destroy(&b);
    guarded_destroy(&c);
    guarded_destroy(&out_a);
    guarded_destroy(&out_b);

    printf("PASS: %s (%s boundary), interleave + split\n",
           name, at_end ? "right" : "left");
    return 0;

fail:
    guarded_destroy(&a);
    guarded_destroy(&b);
    guarded_destroy(&c);
    guarded_destroy(&out_a);
    guarded_destroy(&out_b);
    return 1;
}

int main(void) {
    struct {
        const char *name;
        InterleaveFn interleave;
        SplitFn split;
    } implementations[] = {
        {"C reference", lab_interleave_c, lab_split_c},
        {"inline assembly", lab_interleave_inline, lab_split_inline},
        {"separate assembly", lab_interleave_asm, lab_split_asm}
    };

    for (size_t i = 0; i < sizeof(implementations) / sizeof(implementations[0]); ++i) {
        if (run_case(implementations[i].interleave,
                     implementations[i].split,
                     implementations[i].name, 0) ||
            run_case(implementations[i].interleave,
                     implementations[i].split,
                     implementations[i].name, 1))
            return 1;
    }

    puts("All guard-page tests passed.");
    return 0;
}
