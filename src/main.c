#include <nyx.h>


int test()


{


	// uint64_t n1 = 0x4901;
	// uint64_t n2 = 0x2048;
	// uint64_t added = xtime(n1);
	// printf("%ld\n", sizeof(uint64_t));
	uint8_t data[128];
	for ( int i = 0; i < 128; i++ )


	{


		data[i] = i;


	}  //  for ( int i = 0; i < 128; i++ )


	nyx_encrypt(data, sizeof(data));
	PRINT_HEX(data, sizeof(data));
	nyx_decrypt(data, sizeof(data));
	PRINT_HEX(data, sizeof(data));


	return 0;


}  //  int test()


int main(int argc, char** argv)


{


	(void)argc;
	(void)argv;


	if ( !test() )


	{


		printf("Test succeeded.");


	}  //  if ( test() )


	else


	{


		printf("Test failed.");


	}  //  else


}  //  int main(int argc, char** argv)


