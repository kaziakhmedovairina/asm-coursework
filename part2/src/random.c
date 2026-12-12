#include "random.h"

#include <stdint.h>

uint64_t splitmix64_next(uint64_t *state) {
    uint64_t z = (*state += UINT64_C(0x9E3779B97F4A7C15));

    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);

    return z ^ (z >> 31);
}

int32_t random_int32(uint64_t *state) {
    return (int32_t)(uint32_t)splitmix64_next(state);
}

int32_t random_int32_range(
    uint64_t *state,
    int32_t min_value,
    int32_t max_value
) {
    uint64_t range =
        (uint64_t)((int64_t)max_value - (int64_t)min_value) + 1;

    uint64_t threshold = (uint64_t)(-range) % range;

    uint64_t value;

    do {
        value = splitmix64_next(state);
    } while (value < threshold);

    return (int32_t)(
        (int64_t)min_value + (int64_t)(value % range)
    );
}
