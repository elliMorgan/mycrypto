#include <mycrypto.h>

#ifdef TEST
int CBC_test()


{


	// uint64_t n1 = 0x2;
	// uint64_t n2 = 0x2;
	// uint64_t added = xtime(n1);
	uint8_t data[128*2];
	uint8_t original[128*2];
	uint8_t iv[128];
	uint8_t key[2056*2];
	PCBC_CIPHER pCbcCipher;
	PBLOCK_BASE_CIPHER blockBaseCipher;
	// for ( uint64_t i = 0; i < 2056*2; i++ )
		// key[i] = i+47;
	getrandom(key, sizeof(key), 0);
	getrandom(data, sizeof(data), 0);
	getrandom(iv, sizeof(iv), 0);
	// for ( int i = 0; i < 128; i++ )


	// {


	// 	data[i] = i;


	// }  //  for ( int i = 0; i < 128; i++ )


	memcpy(original, data, sizeof(data));
	NYX_start_operation(key, sizeof(key), &blockBaseCipher);
	CBC_init(blockBaseCipher, iv, sizeof(iv), &pCbcCipher);
	PRINT_HEX(pCbcCipher->iv, (long unsigned int)(pCbcCipher->pBlockBaseCipher->block_len));	
	int r1 = CBC_encrypt(data, sizeof(data), pCbcCipher);
	// int r1 = nyx_encrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	int r2 = CBC_decrypt(data, sizeof(data), pCbcCipher);
	// int r2 = nyx_decrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	CBC_destructor(pCbcCipher);


	return memcmp(data, original, sizeof(data)) | r1 | r2;


}  //  int CBC_test()


int LBC_test()


{


	// uint64_t n1 = 0x2;
	// uint64_t n2 = 0x2;
	// uint64_t added = xtime(n1);
	uint8_t data[128*2];
	uint8_t original[128*2];
	uint8_t iv[128];
	uint8_t key[2056*2];
	PLBC_CIPHER pLbcCipher;
	PBLOCK_BASE_CIPHER blockBaseCipher;
	// for ( uint64_t i = 0; i < 2056*2; i++ )
		// key[i] = i+47;
	getrandom(key, sizeof(key), 0);
	getrandom(data, sizeof(data), 0);
	getrandom(iv, sizeof(iv), 0);
	// for ( int i = 0; i < 128; i++ )


	// {


	// 	data[i] = i;


	// }  //  for ( int i = 0; i < 128; i++ )


	memcpy(original, data, sizeof(data));
	NYX_start_operation(key, sizeof(key), &blockBaseCipher);
	LBC_init(blockBaseCipher, iv, sizeof(iv), &pLbcCipher);
	// PRINT_HEX(*(nyxCipher.key), (long unsigned int)(nyxCipher.keysize));	
	int r1 = LBC_encrypt(data, sizeof(data), pLbcCipher);
	// int r1 = nyx_encrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	int r2 = LBC_decrypt(data, sizeof(data), pLbcCipher);
	// int r2 = nyx_decrypt(data, sizeof(data), key, sizeof(key));
	PRINT_HEX(data, sizeof(data));
	LBC_destructor(pLbcCipher);


	return memcmp(data, original, sizeof(data)) | r1 | r2;


}  //  int LBC_test()


int main(int argc, char** argv)


{


	(void)argc;
	(void)argv;


	for ( int i = 0; i < 100; i++ )


	{


		if ( !LBC_test() && !CBC_test() )


		{


			DEBUGGOOD("Test %d succeeded.\n", i+1);


		}  //  if ( LBC_test() )


		else


		{


			DEBUGBAD("Test %d failed.\n", i+1);
			return 1;


		}  //  else


	}  //  for ( int i = 0; i < 1000; i++ )


	return 0;


}  //  int main(int argc, char** argv)
#endif

