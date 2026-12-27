#include "sha.h"

static uint32_t rotl32(uint32_t x, uint32_t n){
    return (x << n) | (x >> (32 - n));
}

static uint32_t load(const uint8_t *p){
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void store(uint8_t *p, uint64_t x){
    for(int i = 0; i < 8; ++i)
        p[i] = (uint8_t)(x >> (56 - 8*i));
}