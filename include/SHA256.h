#ifndef SHA256_H
#define SHA256_H
#include <stddef.h>
#include <stdio.h>
#include <memory.h>
#include <string.h>
// #include <input.h>
#include <stdlib.h>
#include <assert.h>
#define SHA256_BLOCK_SIZE 32
typedef unsigned char BYTE;
typedef unsigned int  WORD;

typedef struct {
	BYTE data[64];
	WORD datalen;
	unsigned long long bitlen;
	WORD state[8];
} SHA256_CTX;


void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const BYTE data[], size_t len);
void sha256_final(SHA256_CTX *ctx, BYTE hash[]);
BYTE *sha256Digest(BYTE* message, size_t message_length, BYTE* hash, size_t hashSize);
char *sha256Hexdigest(BYTE* message, size_t message_length, char* hash, size_t hashSize);


#endif

