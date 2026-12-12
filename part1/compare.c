#include <stdint.h>

uint32_t reverse_c(uint32_t value)
{
    uint32_t result = 0;

    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (value & 1);
        value >>= 1;
    }

    return result;
}
