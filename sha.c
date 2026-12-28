#include "sha.h"
#include <stdlib.h>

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

static uint32_t Ch(uint32_t x, uint32_t y, uint32_t z){
    return (x & y) ^ (~x & z);
}

static uint32_t Parity(uint32_t x, uint32_t y, uint32_t z){
    return x ^ y ^ z;
}

static uint32_t Maj(uint32_t x, uint32_t y, uint32_t z){
    return (x & y) ^ (x & z) ^ (y & z);
}

static uint32_t f(uint32_t t, uint32_t x, uint32_t y, uint32_t z){
    if(t < 20)  
        return Ch(x, y, z);
    if(t < 40)
        return Parity(x, y, z);
    if(t < 60)
        return Maj(x, y, z);
    return Parity(x, y, z);
}

static const uint32_t K[4] = {0x5a827999, 0x6ed9eba1, 0x8f1bbcdc, 0xca62c1d6};

static void process(const uint8_t *block, uint32_t H[5]){
    uint32_t W[80];
    schedule(block, W);
    
    uint32_t a = H[0], b = H[1], c = H[2], d = H[3], e = H[4];
    for(int i = 0; i < 80; ++i){
        uint32_t T = rotl32(a, 5) + f(i, b, c, d) + e + K[i/20] + W[i];
        e = d;
        d = c;
        c = rotl32(b, 30);
        b = a;
        a = T;
    }

    H[0] += a;
    H[1] += b;
    H[2] += c;
    H[3] += d;
    H[4] += e;
}

int sha1_compute(const uint8_t *M, size_t len, uint8_t result[20]){
    uint32_t H[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    
    size_t padded_len = 0;
    uint8_t *padded = pad(M, len, &padded_len);
    if(padded == NULL) return -1;

    for(size_t i = 0; i < padded_len; i += 64){
        const uint8_t *block = padded + i;
        process(block, H);
    }

    free(padded);

    for(int i = 0; i < 5; ++i)
        for(int j = 0; j < 4; ++j)
            result[i*4 + j] = (uint8_t)(H[i] >> (24 - 8*j));

    return 0;
}

void sha1_init(sha1_ctx *ctx){
    ctx->H[0] = 0x67452301;
    ctx->H[1] = 0xefcdab89;
    ctx->H[2] = 0x98badcfe;
    ctx->H[3] = 0x10325476;
    ctx->H[4] = 0xc3d2e1f0;
    ctx->total_len = 0;
    ctx->buff_len = 0;
}

void sha1_update(sha1_ctx *ctx, const void *data, size_t len){
    const uint8_t *x = data;
    ctx->total_len += len;
    
    for(size_t i = 0; i < len; ++i){
        ctx->buff[ctx->buff_len++] = x[i];
        if(ctx->buff_len == 64){
            process(ctx->buff, ctx->H);
            ctx->buff_len = 0;
        }
    }
}

void sha1(sha1_ctx *ctx, uint8_t result[20]){
    uint64_t l = ctx->total_len * 8;

    ctx->buff[ctx->buff_len++] = 0x80;
    if(ctx->buff_len > 56){
        for(; ctx->buff_len < 64;) 
            ctx->buff[ctx->buff_len++] = 0;
        process(ctx->buff, ctx->H);
        ctx->buff_len = 0;
    }
    
    for(; ctx->buff_len < 56;)
        ctx->buff[ctx->buff_len++] = 0;
    
    store(ctx->buff + 56, l);
    process(ctx->buff, ctx->H);

    for(int i = 0; i < 5; ++i)
        for(int j = 0; j < 4; ++j)
            result[i*4 + j] = (uint8_t)(ctx->H[i] >> (24 - 8*j));
}