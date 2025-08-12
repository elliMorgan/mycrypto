#ifndef SHA256_H
#define SHA256_H


#include <mycrypto.h>

typedef uint32_t SHA256_word_t;

#define SHA256_DIGEST_SIZE 256/8

typedef struct t_sha256_state {
    SHA256_word_t h[8];
    uint8_t buf[BLOCK_SIZE];    /** 16 words **/
    unsigned curlen;            /** Useful message bytes in buf[] (leftmost) **/
    SHA256_word_t totbits[2];     /** Total message length in bits **/
    size_t digest_size;         /** Actual digest size in bytes **/
} SHA256_STATE, *PSHA256_STATE;

int SHA256_destroy(PSHA256_STATE shaState);
int SHA256_update(PSHA256_STATE hs, const uint8_t *buf, size_t len);
int SHA256_digest(const PSHA256_STATE shaState, uint8_t *digest, size_t digest_size);
int SHA256_copy(const PSHA256_STATE src, PSHA256_STATE dst);
int SHA256_pbkdf2_hmac_assist(const PSHA256_STATE inner, const PSHA256_STATE outer,
                                             const uint8_t *first_hmac,
                                             uint8_t *result,
                                             size_t iterations,
                                             size_t digest_size);
int SHA256_init(PSHA256_STATE *shaState);
#endif

