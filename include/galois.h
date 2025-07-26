#ifndef GALOIS_H
#define GALOIS_H
#include <nyx.h>


// m(x) = x^64 + x^4 + x^3 + x + 1
#define MOD UINT64_C(31128880624384868353)


uint64_t gadd(uint64_t n1, uint64_t n2);
uint64_t gmul(uint64_t n1, uint64_t n2);


#endif

