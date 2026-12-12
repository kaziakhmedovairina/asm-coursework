#ifndef RANDOM_H
#define RANDOM_H

#include <stdint.h>

uint64_t splitmix64_next(uint64_t *state);

int32_t random_int32(uint64_t *state);

int32_t random_int32_range(
    uint64_t *state,
    int32_t min_value,
    int32_t max_value
);

#endif
