#include <nyx.h>


uint64_t gadd(uint64_t n1, uint64_t n2)


{


	return n1 ^ n2;


}  //  int gadd(uint64_t n)


uint64_t xtime(uint64_t p)


{


	return (p<<1)^(((p>>63)&1)*0x1b);


}  //  uint64_t xtime(uint64_t p)


uint64_t gmul(uint64_t n1, uint64_t n2)


{


	// uint64_t accumulator = 0;


	// while ( n1 && n2 )


	// {


	// 	if ( n2 & 1 )
	// 		accumulator^=n1;
	// 	if ( a & 0x10000000000000000 )
	// 		n1 = (n1 << 1)^0x1000000000000001BULL;
	// 	else
	// 		n1<<=1;
	// 	n2 >>= 1;

	// }  //  while ( n1 && n2 )
	uint64_t m = n1*n2;
	return (m)^(((m>>63)&1)*0x1B);


}  //  uint64_t gmul(uint64_t n1, uint64_t n2)

