#ifndef SHA_H
#define SHA_H

#include <stddef.h>
#include <stdint.h>

int sha1_compute(const uint8_t *M, size_t len, uint8_t result[20]);

typedef struct{
    uint32_t H[5];
    uint64_t total_len;
    uint8_t buff[64];
    size_t buff_len;
} sha1_ctx;

void sha1_init(sha1_ctx *ctx);
void sha1_update(sha1_ctx *ctx, const void *data, size_t len);
void sha1(sha1_ctx *ctx, uint8_t result[20]);

#endif