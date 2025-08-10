#include <mycrypto.h>


uint64_t gadd64(uint64_t n1, uint64_t n2)


{


	return n1 ^ n2;


}  //  int gadd64(uint64_t n)


uint64_t xtime64(uint64_t p)


{


	return (p<<1)^(((p>>63)&1)*0x1b);


}  //  uint64_t xtime64(uint64_t p)


uint64_t gmul64(uint64_t n1, uint64_t n2)


{


	uint64_t accumulator = 0;


	for ( int i = 0; i < 64; i++ )


	{


		if ( n2 & 1 )
			accumulator^=n1;
		uint64_t high_bit = n1 & 0x8000000000000000ULL;
		n1<<=1;
		if ( high_bit )
			n1^=0x1B;
		n2>>=1;


	}  //  for ( int i = 0; i < 64; i++ )


	return accumulator;


}  //  uint64_t gmul64(uint64_t n1, uint64_t n2)


uint64_t gpow64(uint64_t n1, uint64_t n2)


{


    uint64_t result = 1;
    while ( n2 )


    {
  

        if ( n2 & 1 ) result = gmul64(result, n1);
        n1 = gmul64(n1, n1);
        n2 >>= 1;
  

    }  //  while ( n2 )


    return result;


}  //  uint64_t gpow64(uint64_t n1, uint64_t n2)

