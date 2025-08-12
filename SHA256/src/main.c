#include <SHA256.h>

#ifdef TEST
int test()


{


	// uint64_t n1 = 0x2;
	// uint64_t n2 = 0x2;
	// uint64_t added = xtime(n1);
	uint8_t data[] = "The quick brown fox jumps over the lazy dof";
	uint8_t correct_hash[] = {0xd7, 0xa8, 0xfb, 0xb3, 0x7, 0xd7, 0x80, 0x94, 0x69, 0xca, 0x9a, 0xbc, 0xb0, 0x8, 0x2e, 0x4f, 0x8d, 0x56, 0x51, 0xe4, 0x6d, 0x3c, 0xdb, 0x76, 0x2d, 0x2, 0xd0, 0xbf, 0x37, 0xc9, 0xe5, 0x92};
	uint8_t hash[SHA256_DIGEST_SIZE];
	// uint8_t original[128*2];
	// uint8_t key[2056*2];
	PSHA256_STATE pSha256State;
	// for ( uint64_t i = 0; i < 2056*2; i++ )
		// key[i] = i+47;
	// getrandom(key, sizeof(key), 0);
	// getrandom(data, sizeof(data), 0);
	// for ( int i = 0; i < 128; i++ )


	// {


	// 	data[i] = i;


	// }  //  for ( int i = 0; i < 128; i++ )


	// memcpy(original, data, sizeof(data));
	// NYX_start_operation(key, sizeof(key), &blockBaseCipher);
	SHA256_init(&pSha256State);
	// PRINT_HEX(*(nyxCipher.key), (long unsigned int)(nyxCipher.keysize));	
	int r1 = SHA256_update(pSha256State, data, sizeof(data) - 1);

	// int r1 = nyx_encrypt(data, sizeof(data), key, sizeof(key));
	// PRINT_HEX(data, sizeof(data));
	int r2 = SHA256_digest(pSha256State, hash, SHA256_DIGEST_SIZE);
	SHA256_destroy(pSha256State);
	PRINT_HEX(hash, sizeof(hash));
	// int r2 = nyx_decrypt(data, sizeof(data), key, sizeof(key));
	// PRINT_HEX(data, sizeof(data));
	// NYX_stop_operation(blockBaseCipher);


	return memcmp(hash, correct_hash, sizeof(hash)) | r1 | r2;


}  //  int test()


int main(int argc, char** argv)


{


	(void)argc;
	(void)argv;


	// for ( int i = 0; i < 100; i++ )


	// {


		if ( !test() )


		{


			DEBUGGOOD("Test succeeded.\n");


		}  //  if ( test() )


		else


		{


			DEBUGBAD("Test failed.\n");
			return 1;


		}  //  else


	// }  //  for ( int i = 0; i < 1000; i++ )


	return 0;


}  //  int main(int argc, char** argv)
#endif

