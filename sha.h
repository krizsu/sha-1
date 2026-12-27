#ifndef SHA_H
#define SHA_H

#include <stddef.h>
#include <stdint.h>

int sha1(const uint8_t *M, size_t len, uint8_t result[20]);

#endif