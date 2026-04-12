#include <mycrypto.h>


uint64_t gadd64(uint64_t n1, uint64_t n2)


{


	return n1 ^ n2;


}  //  int gadd64(uint64_t n)


uint64_t xtime64(uint64_t p)


{


	return (p<<1)^(((p>>63)&1)*0x1b);


}  //  uint64_t xtime64(uint64_t p)



// Addition in GF(64)


uint64_t gmul64(uint64_t n1, uint64_t n2)


{


	uint64_t accumulator = 0;


	for ( int i = 0; i < 64; i++ )


	{


		accumulator^=(n1 * (BITREAD(n2, 0)));
		n1=((n1<<1)^(0x1B*(BITREAD(n1,63))));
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

