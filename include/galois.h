#ifndef GALOIS_H
#define GALOIS_H
#include <mycrypto.h>


// m(x) = x^64 + x^4 + x^3 + x + 1 = 10000000000000000000000000000000000000000000000000000000000011011
#define MOD UINT64_C(0x1000000000000001B)
#define BITREAD(flag, pos) (flag>>pos) & (0x1ULL)

uint64_t gadd64(uint64_t n1, uint64_t n2);
uint64_t xtime64(uint64_t p);
uint64_t gmul64(uint64_t n1, uint64_t n2);
uint64_t gpow64(uint64_t n1, uint64_t n2);


#endif

