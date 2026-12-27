#ifndef SHA_H
#define SHA_H

#include <stddef.h>
#include <stdint.h>

int sha1(const uint8_t *M, size_t len, uint8_t result[20]);

typedef struct{
    uint32_t H[5];
    uint64_t total_len;
    uint8_t buff[64];
    size_t buff_len;
} sha1_ctx;

void init(sha1_ctx *ctx);

#endif