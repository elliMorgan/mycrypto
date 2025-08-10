#include <mycrypto.h>

#ifdef TEST
int test()


{


	// uint64_t n1 = 0x2;
	// uint64_t n2 = 0x2;
	// uint64_t added = xtime(n1);
	uint8_t data[128];
	uint8_t original[128];
	uint8_t key[2056*2];
	PBLOCK_BASE_CIPHER blockBaseCipher;
	for ( uint64_t i = 0; i < 2056*2; i++ )
		key[i] = i+47;
	for ( int i = 0; i < 128; i++ )


	{


		data[i] = i;


	}  //  for ( int i = 0; i < 128; i++ )


	memcpy(original, data, sizeof(data));
	NYX_start_operation(key, sizeof(key), &blockBaseCipher);
	// PRINT_HEX(*(nyxCipher.key), (long unsigned int)(nyxCipher.keysize));	
	int r1 = NYX_encrypt(blockBaseCipher, data, sizeof(data));
	// int r1 = nyx_encrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	int r2 = NYX_decrypt(blockBaseCipher, data, sizeof(data));
	// int r2 = nyx_decrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	NYX_stop_operation(blockBaseCipher);


	return memcmp(data, original, sizeof(data)) | r1 | r2;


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
#endif

