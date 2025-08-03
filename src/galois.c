#include <nyx.h>


uint64_t gadd(uint64_t n1, uint64_t n2)


{


	return n1 ^ n2;


}  //  int gadd(uint64_t n)


uint64_t xtime(uint64_t p)


{


	return (p<<1)^(((p>>63)&1)*0x1b);


}  //  uint64_t xtime(uint64_t p)


// uint64_t gmul(uint64_t n1, uint64_t n2)


// {


// 	return (n1*n2)%MOD;


// }  //  uint64_t gmul(uint64_t n1, uint64_t n2)

