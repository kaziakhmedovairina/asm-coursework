#include "lab.h"

#include <stdio.h>
#include <stddef.h>

int main(void) {
    printf("sizeof(LabArgs) = %zu\n", sizeof(LabArgs));

    printf("offsetof(tag)   = %zu\n", offsetof(LabArgs, tag));
    printf("offsetof(n)     = %zu\n", offsetof(LabArgs, n));
    printf("offsetof(a)     = %zu\n", offsetof(LabArgs, a));
    printf("offsetof(b)     = %zu\n", offsetof(LabArgs, b));
    printf("offsetof(c)     = %zu\n", offsetof(LabArgs, c));
    printf("offsetof(out_a) = %zu\n", offsetof(LabArgs, out_a));
    printf("offsetof(out_b) = %zu\n", offsetof(LabArgs, out_b));

    printf("sizeof(LabResult) = %zu\n", sizeof(LabResult));
    printf("offsetof(status)    = %zu\n", offsetof(LabResult, status));
    printf("offsetof(processed) = %zu\n", offsetof(LabResult, processed));

    return 0;
}
