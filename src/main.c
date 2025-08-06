#include <nyx.h>


int test()


{


	uint64_t n1 = 0x2;
	// uint64_t n2 = 0x2;
	// uint64_t added = xtime(n1);
	// uint8_t data[128];
	// uint8_t original[128];
	// for ( int i = 0; i < 128; i++ )


	// {


	// 	data[i] = i;


	// }  //  for ( int i = 0; i < 128; i++ )
	// memcpy(original, data, sizeof(data));


	// int r1 = nyx_encrypt(data, sizeof(data));
	// PRINT_HEX(data, sizeof(data));
	// int r2 = nyx_decrypt(data, sizeof(data));
	// PRINT_HEX(data, sizeof(data));


	// return memcmp(data, original, sizeof(data)) | r1 | r2;
	DEBUGSTATUS("POLY MULT INV OF 0x%.2lX = 0x%.2lX\n", n1, gpow(n1, 0xFFFFFFFFFFFFFFFEULL));

	return 0;

}  //  int test()


int main(int argc, char** argv)


{


	(void)argc;
	(void)argv;


	if ( !test() )


	{


		DEBUGGOOD("Test succeeded.\n");


	}  //  if ( test() )


	else


	{


		DEBUGBAD("Test failed.\n");


	}  //  else


}  //  int main(int argc, char** argv)


