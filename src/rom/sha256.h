/* Compact FIPS 180-4 SHA-256 (streaming + hex formatter, zero external dependencies). */
#ifndef BTDD_SHA256_H
#define BTDD_SHA256_H
#include <stddef.h>
#include <stdint.h>

typedef struct Sha256 {
    uint32_t h[8];
    uint64_t total;
    uint8_t buf[64];
    size_t len;
} Sha256;

void sha256_init(Sha256 *s);
void sha256_update(Sha256 *s, const void *data, size_t n);
void sha256_final(Sha256 *s, uint8_t out[32]);
void sha256_hex(const uint8_t digest[32], char hex[65]);
int sha256_file_hex(const char *path, char hex[65]); /* 0 on success, -1 on I/O error */

#endif
