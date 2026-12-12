#include <stdio.h>
#include <stddef.h>
#include <limits.h>
#include <stdint.h>

int main(void)
{
    int signed_i = -1;
    unsigned unsigned_i = UINT_MAX;
    size_t size_i = SIZE_MAX;

    printf("int:     -1 < 1  -> %d\n", signed_i < 1);
    printf("unsigned: UINT_MAX < 1 -> %d\n", unsigned_i < 1);
    printf("size_t:   SIZE_MAX < 1 -> %d\n", size_i < 1);

    puts("int increment at INT_MAX: signed overflow is undefined behavior.");
    puts("unsigned increment at UINT_MAX: wraps to 0.");
    puts("size_t increment at SIZE_MAX: wraps to 0.");

    return 0;
}
