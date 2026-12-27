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

static uint8_t *pad(const uint8_t *M, size_t len, size_t *padded_len){
    uint64_t l = (uint64_t)len * 8;
    uint64_t k = (512 + 447 - (l % 512)) % 512;
    size_t total = (size_t)((l + 1 + k + 64) / 8);

    uint8_t *padded = calloc(total, 1);
    if(padded == NULL) return NULL;

    for(size_t i = 0; i < len; ++i)
        padded[i] = M[i];

    padded[len] = 0x80;
    store(padded + total - 8, l);

    *padded_len = total;
    return padded;
}

static void schedule(const uint8_t *block, uint32_t W[80]){
    for(int i = 0; i < 16; ++i)
        W[i] = load(block + 4*i);
    for(int i = 16; i < 80; ++i)
        W[i] = rotl32(W[i-3] ^ W[i-8] ^ W[i-14] ^ W[i-16], (uint32_t)1);
}