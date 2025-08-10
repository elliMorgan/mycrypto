#include <mycrypto.h>


typedef struct


{


	int keysize;
	uint8_t *key;


} CIPHER_BLOCK_STATE, *PCIPHER_BLOCK_STATE;


static uint8_t lookup_table[] = {
//  0x0   0x1   0x2   0x3   0x4   0x5   0x6   0x7   0x8   0x9   0xa   0xb   0xc   0xd   0xe   0xf   
	0xcd, 0x88, 0x2f, 0xd5, 0xc4, 0xd , 0xcb, 0x93, 0x90, 0x15, 0x51, 0xf2, 0x9f, 0xf , 0x4a, 0xad,   //  0x0
	0xe , 0xec, 0x8e, 0x8a, 0x36, 0x3 , 0x89, 0xd3, 0x63, 0x3c, 0x81, 0x49, 0xf0, 0x7c, 0xa5, 0x57,   //  0x1
	0xd1, 0x76, 0xdb, 0x47, 0xbe, 0xb3, 0xe9, 0x99, 0x92, 0xa0, 0xd4, 0x6 , 0x7d, 0xc6, 0xaa, 0xbd,   //  0x2
	0x8c, 0x18, 0xbf, 0xfb, 0x91, 0x17, 0x67, 0x2c, 0x16, 0x9e, 0x10, 0x32, 0xd6, 0x20, 0xbc, 0xc7,   //  0x3
	0xcc, 0x42, 0xa3, 0x58, 0x74, 0x27, 0xdc, 0xe2, 0x9a, 0x1 , 0xde, 0xe1, 0x6b, 0xc3, 0xee, 0xa ,   //  0x4
	0xcf, 0x95, 0x43, 0x5d, 0x4f, 0x60, 0x4b, 0xea, 0x2 , 0x7b, 0xf7, 0xe0, 0x39, 0x72, 0x41, 0x2d,   //  0x5
	0x96, 0xda, 0xe8, 0x3e, 0xed, 0x52, 0x55, 0xd9, 0x1f, 0x62, 0x68, 0x3a, 0x97, 0x28, 0x1c, 0x6e,   //  0x6
	0xa2, 0x85, 0x7f, 0x87, 0x66, 0xef, 0x80, 0xa8, 0x35, 0xa1, 0x73, 0xc8, 0xd0, 0x75, 0xa4, 0x44,   //  0x7
	0xbb, 0xb2, 0xb5, 0x9 , 0x2b, 0xb1, 0xff, 0x5b, 0x40, 0x29, 0x5f, 0xfe, 0xe5, 0xce, 0x6f, 0xac,   //  0x8
	0xdf, 0x5c, 0xc9, 0x8f, 0x8d, 0xfd, 0xb9, 0x45, 0xfa, 0x1e, 0x5 , 0xdd, 0xf4, 0x7a, 0x13, 0xc0,   //  0x9
	0x7e, 0x2a, 0x24, 0xb7, 0x9b, 0x6c, 0xf9, 0x83, 0xf3, 0xf1, 0x94, 0x79, 0x53, 0x26, 0xd7, 0x70,   //  0xa
	0x12, 0xe7, 0xf6, 0x0 , 0xa6, 0x61, 0x2e, 0x5e, 0x38, 0x6a, 0x54, 0x37, 0x4 , 0xfc, 0x3f, 0x3d,   //  0xb
	0x86, 0x23, 0x56, 0x7 , 0xe4, 0x21, 0x5a, 0xc1, 0x19, 0x64, 0xab, 0x84, 0xca, 0xba, 0x50, 0x9d,   //  0xc
	0xf8, 0x6d, 0x1a, 0x1b, 0x59, 0xd8, 0xb , 0x8b, 0x4c, 0xf5, 0x71, 0xb6, 0x25, 0xeb, 0x48, 0xc ,   //  0xd
	0xd2, 0x22, 0xc2, 0x31, 0x11, 0xb4, 0xa7, 0xb8, 0x98, 0x78, 0x9c, 0xae, 0x3b, 0xc5, 0x8 , 0xe6,   //  0xe
	0x4e, 0x1d, 0x46, 0xaf, 0xa9, 0x82, 0xb0, 0x4d, 0x30, 0x77, 0xe3, 0x69, 0x14, 0x65, 0x34, 0x33,   //  0xf
};


static uint8_t reverse_lookup_table[] = {
//  0x0   0x1   0x2   0x3   0x4   0x5   0x6   0x7   0x8   0x9   0xa   0xb   0xc   0xd   0xe   0xf   
	0xb3, 0x49, 0x58, 0x15, 0xbc, 0x9a, 0x2b, 0xc3, 0xee, 0x83, 0x4f, 0xd6, 0xdf, 0x5 , 0x10, 0xd ,   //  0x0
	0x3a, 0xe4, 0xb0, 0x9e, 0xfc, 0x9 , 0x38, 0x35, 0x31, 0xc8, 0xd2, 0xd3, 0x6e, 0xf1, 0x99, 0x68,   //  0x1
	0x3d, 0xc5, 0xe1, 0xc1, 0xa2, 0xdc, 0xad, 0x45, 0x6d, 0x89, 0xa1, 0x84, 0x37, 0x5f, 0xb6, 0x2 ,   //  0x2
	0xf8, 0xe3, 0x3b, 0xff, 0xfe, 0x78, 0x14, 0xbb, 0xb8, 0x5c, 0x6b, 0xec, 0x19, 0xbf, 0x63, 0xbe,   //  0x3
	0x88, 0x5e, 0x41, 0x52, 0x7f, 0x97, 0xf2, 0x23, 0xde, 0x1b, 0xe , 0x56, 0xd8, 0xf7, 0xf0, 0x54,   //  0x4
	0xce, 0xa , 0x65, 0xac, 0xba, 0x66, 0xc2, 0x1f, 0x43, 0xd4, 0xc6, 0x87, 0x91, 0x53, 0xb7, 0x8a,   //  0x5
	0x55, 0xb5, 0x69, 0x18, 0xc9, 0xfd, 0x74, 0x36, 0x6a, 0xfb, 0xb9, 0x4c, 0xa5, 0xd1, 0x6f, 0x8e,   //  0x6
	0xaf, 0xda, 0x5d, 0x7a, 0x44, 0x7d, 0x21, 0xf9, 0xe9, 0xab, 0x9d, 0x59, 0x1d, 0x2c, 0xa0, 0x72,   //  0x7
	0x76, 0x1a, 0xf5, 0xa7, 0xcb, 0x71, 0xc0, 0x73, 0x1 , 0x16, 0x13, 0xd7, 0x30, 0x94, 0x12, 0x93,   //  0x8
	0x8 , 0x34, 0x28, 0x7 , 0xaa, 0x51, 0x60, 0x6c, 0xe8, 0x27, 0x48, 0xa4, 0xea, 0xcf, 0x39, 0xc ,   //  0x9
	0x29, 0x79, 0x70, 0x42, 0x7e, 0x1e, 0xb4, 0xe6, 0x77, 0xf4, 0x2e, 0xca, 0x8f, 0xf , 0xeb, 0xf3,   //  0xa
	0xf6, 0x85, 0x81, 0x25, 0xe5, 0x82, 0xdb, 0xa3, 0xe7, 0x96, 0xcd, 0x80, 0x3e, 0x2f, 0x24, 0x32,   //  0xb
	0x9f, 0xc7, 0xe2, 0x4d, 0x4 , 0xed, 0x2d, 0x3f, 0x7b, 0x92, 0xcc, 0x6 , 0x40, 0x0 , 0x8d, 0x50,   //  0xc
	0x7c, 0x20, 0xe0, 0x17, 0x2a, 0x3 , 0x3c, 0xae, 0xd5, 0x67, 0x61, 0x22, 0x46, 0x9b, 0x4a, 0x90,   //  0xd
	0x5b, 0x4b, 0x47, 0xfa, 0xc4, 0x8c, 0xef, 0xb1, 0x62, 0x26, 0x57, 0xdd, 0x11, 0x64, 0x4e, 0x75,   //  0xe
	0x1c, 0xa9, 0xb , 0xa8, 0x9c, 0xd9, 0xb2, 0x5a, 0xd0, 0xa6, 0x98, 0x33, 0xbd, 0x95, 0x8b, 0x86,   //  0xf


};


static void sub_table(STATE_8_BIT *state8)


{


	for ( int i = 0; i < 4; i++ )


	{


		for ( int j = 0; j < 32; j++ )


		{


			(*state8)[i][j] = lookup_table[(*state8)[i][j]];


		}  //  for ( int i = 0; i < 32; i++ )


	}  //  for ( int i = 0; i < 4; i++ )


}  //  static void sub_table(STATE_8_BIT *state8)


// void 


static void inv_sub_table(STATE_8_BIT *state8)


{


	for ( int i = 0; i < 4; i++ )


	{


		for ( int j = 0; j < 32; j++ )


		{


			(*state8)[i][j] = reverse_lookup_table[(*state8)[i][j]];


		}  //  for ( int i = 0; i < 32; i++ )


	}  //  for ( int i = 0; i < 4; i++ )


}  //  static void inv_sub_table(STATE_8_BIT *state8)


static void mix_rows(STATE_64_BIT* state64)


{


	uint64_t tmp = (*state64)[0][0];
	(*state64)[0][0] = (*state64)[1][0];
	(*state64)[1][0] = (*state64)[2][0];
	(*state64)[2][0] = (*state64)[3][0];
	(*state64)[3][0] = tmp;


	tmp = (*state64)[0][1];
	(*state64)[0][1] = (*state64)[2][1];
	(*state64)[2][1] = tmp;
	
	tmp = (*state64)[1][1];	
	(*state64)[1][1] = (*state64)[3][1];


	(*state64)[3][1] = tmp;

	
	// // uint64_t tmp2 = (*state64)[1][2];
	// // uint64_t tmp3 = (*state64)[2][2];
	// // tmp = (*state64)[0][2];
	// // (*state64)[0][2] = (*state64)[3][2];
	// // (*state64)[1][2] = tmp;
	// // (*state64)[2][2] = tmp2;
	// // (*state64)[3][2] = tmp3;
	tmp = (*state64)[3][2];
	(*state64)[3][2] = (*state64)[2][2];
	(*state64)[2][2] = (*state64)[1][2];
	(*state64)[1][2] = (*state64)[0][2];
	(*state64)[0][2] = tmp;

	
	tmp = (*state64)[0][3];
	(*state64)[0][3] = (*state64)[1][3];
	(*state64)[1][3] = (*state64)[2][3];
	(*state64)[2][3] = (*state64)[3][3];
	(*state64)[3][3] = tmp;


}  //  static void mix_rows(STATE_64_BIT* state64)


static void inv_mix_rows(STATE_64_BIT *state64)


{


	uint64_t tmp = (*state64)[3][0];


	(*state64)[3][0] = (*state64)[2][0];
	(*state64)[2][0] = (*state64)[1][0];
	(*state64)[1][0] = (*state64)[0][0];
	(*state64)[0][0] = tmp;


	tmp = (*state64)[3][1];
	(*state64)[3][1] = (*state64)[1][1];
	(*state64)[1][1] = tmp;

	tmp = (*state64)[2][1];
	(*state64)[2][1] = (*state64)[0][1];
	(*state64)[0][1] = tmp;


	tmp = (*state64)[3][2];
	(*state64)[3][2] = (*state64)[0][2];
	(*state64)[0][2] = (*state64)[1][2];
	(*state64)[1][2] = (*state64)[2][2];
	(*state64)[2][2] = tmp;


	tmp = (*state64)[0][3];
	(*state64)[0][3] = (*state64)[3][3];
	(*state64)[3][3] = (*state64)[2][3];
	(*state64)[2][3] = (*state64)[1][3];
	(*state64)[1][3] = tmp;


}  //  static void inv_mix_rows(STATE_64_BIT *state64)


static void mix_columns(STATE_64_BIT *state64)


{


	for ( int i = 0; i < 4; i++ )


	{


		uint64_t r0 = (*state64)[0][i];
		uint64_t r1 = (*state64)[1][i];
		uint64_t r2 = (*state64)[2][i];
		uint64_t r3 = (*state64)[3][i];


		(*state64)[0][i] = gmul64(0xf, r0) ^ gmul64(0x8, r1) ^ gmul64(0x1, r2) ^ gmul64(0x3, r3);
		(*state64)[1][i] = gmul64(0x3, r0) ^ gmul64(0xf, r1) ^ gmul64(0x8, r2) ^ gmul64(0x1, r3);
		(*state64)[2][i] = gmul64(0x1, r0) ^ gmul64(0x3, r1) ^ gmul64(0xf, r2) ^ gmul64(0x8, r3);
		(*state64)[3][i] = gmul64(0x8, r0) ^ gmul64(0x1, r1) ^ gmul64(0x3, r2) ^ gmul64(0xf, r3);


	}  //  for ( int i = 0; i < 4; i++ )


}  //  static void mix_columns(STATE_64_BIT *state64)


static void inv_mix_columns(STATE_64_BIT *state64)


{


	for ( int i = 0; i < 4; i++ )


	{


		uint64_t r0 = (*state64)[0][i];
		uint64_t r1 = (*state64)[1][i];
		uint64_t r2 = (*state64)[2][i];
		uint64_t r3 = (*state64)[3][i];		


		(*state64)[0][i] = gmul64(8319119876378817396, r0) ^ gmul64(2531906049332683554, r1) ^ gmul64(3978709506094217014, r2) ^ gmul64(3617008641903833650, r3);
		(*state64)[1][i] = gmul64(3617008641903833650, r0) ^ gmul64(8319119876378817396, r1) ^ gmul64(2531906049332683554, r2) ^ gmul64(3978709506094217014, r3);
		(*state64)[2][i] = gmul64(3978709506094217014, r0) ^ gmul64(3617008641903833650, r1) ^ gmul64(8319119876378817396, r2) ^ gmul64(2531906049332683554, r3);
		(*state64)[3][i] = gmul64(2531906049332683554, r0) ^ gmul64(3978709506094217014, r1) ^ gmul64(3617008641903833650, r2) ^ gmul64(8319119876378817396, r3);


	}  //  for ( int i = 0; i < 4; i++ )


}  //  static void inv_mix_columns(STATE_64_BIT *state64)


static void AddKey(uint64_t *state64, uint64_t *key, int nmemb_key)


{


	for ( int i = 0; i < nmemb_key; i++ )
		state64[i%16]^=key[i];


}  //  static void AddKey(uint64_t *state64, uint64_t *key, int nmemb_key)


static uint64_t keysum(uint64_t *key, int keysize)


{


	// DEBUGSTATUS("Summing up key (%d elements)\n", keysize);
	uint64_t ks = 0;
	for ( int i = 0; i < keysize; i++ )


	{


		ks^=key[i];


	}  //  for ( int i = 0; i < keysize; i++ )
	// DEBUGGOOD("Key summed.\n");


	// DEBUGSTATUS("Returning\n");
	return ks;


}  //  static uint64_t keysum(uint64_t *key, int keysize)


#define ROTL8(x,shift) ((uint8_t) ((x) << (shift)) | ((x) >> (8 - (shift))))


static uint8_t determine_crypto_ops(int ks, int r)


{


	int c = 0;
	int d = 0xff;
	do


	{


		c^=(ks^r);
		c^=(c<<(r^1));
		c^=(c<<(r^2));
		c^=(c<<(r^3));
		c^=(c<<(r^4));
		d^=((c & d) ? d^c : (d<<2)^d^c);


	} while ( c > 0 );

	return lookup_table[(uint8_t)(((ROTL8(ks, 1) ^ ROTL8(ks, 2) ^ ROTL8(ks, 3) ^ ROTL8(ks, 4) ^ ROTL8(ks, 5) ^ ks) | ( ROTL8(r, 1) ^ ROTL8(r, 2) ^ ROTL8(r, 3) ^ ROTL8(r, 4) ^ ROTL8(r, 5) ^ r)))];


}  //  static uint8_t determine_crypto_ops(int ks, int r)


static int nyx_encrypt(uint8_t *data, int data_size, uint8_t *key, int keysize)


{


	DEBUGSTATUS("Encrypting\n");
	// PRINT_HEX(key, (long unsigned int)keysize);
	if ( data_size != 128 )
		return INVALID_DATALENGTH;


	// if ( keysize != 1028 && keysize != 2056 && keysize != 4112 )
	// 	return INVALID_KEYLENGTH;


	int Nr = (keysize^0x40);
	// (void)key;


	STATE_8_BIT *state8 = (STATE_8_BIT*)data;
	STATE_64_BIT *state64 = (STATE_64_BIT*)data;
	uint64_t ks = keysum((uint64_t*)key, keysize/sizeof(uint64_t));
	// DEBUGSTATUS("Out\n");


	for ( int r = 0; r < Nr; r++ )


	{


		// DEBUGGOOD("Round: %d\n", r);
		// DEBUGSTATUS("Doing switch\n");
		int o = determine_crypto_ops(ks, r);
		// DEBUGGOOD("O: %.2X\n", o);
		switch ( (o) % 5 )


		{


		case 0x0:
			// DEBUGGOOD("0\n");
			sub_table(state8);
			mix_rows(state64);
			mix_columns(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			break;
		case 0x1:
			// DEBUGGOOD("1\n");
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			mix_columns(state64);
			mix_rows(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			mix_rows(state64);
			mix_columns(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			break;
		case 0x2:
			// DEBUGGOOD("2\n");
			mix_columns(state64);
			mix_rows(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			mix_columns(state64);
			mix_rows(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			break;
		default:
			// DEBUGGOOD("Default\n");
			mix_columns(state64);
			mix_columns(state64);
			mix_rows(state64);
			mix_columns(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			break;


		}  //  switch ( ks % r )


	}  //  for ( int r = 0; r < Nr; r++ )


	DEBUGGOOD("Encrypted\n");


	return 0;


}  //  static int nyx_encrypt(uint8_t *data, int data_size, uint8_t *key, int keysize)


static int nyx_decrypt(uint8_t *data, int data_size, uint8_t *key, int keysize)


{


	DEBUGGOOD("Decrypting\n");
	PRINT_HEX(key, (long unsigned int)keysize);
	if ( data_size != 128 )
		return INVALID_DATALENGTH;


	// if ( keysize != 1028 && keysize != 2056 && keysize != 4112 )
	// 	return INVALID_KEYLENGTH;


	int Nr = (keysize^0x40);
	// uint64_t *key64 = (uint64_t*)key;
	// (void)key64;


	uint64_t ks = keysum((uint64_t*)key, keysize/sizeof(uint64_t));
	STATE_8_BIT *state8 = (STATE_8_BIT*)data;
	STATE_64_BIT *state64 = (STATE_64_BIT*)data;


	for ( int r = Nr-1; r >= 0; r-- )


	{


		// DEBUGSTATUS("%ld\n", ks % (r+1));


		switch ( determine_crypto_ops(ks, r) % (5) )


		{


		case 0:
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_columns(state64);
			inv_mix_rows(state64);
			inv_sub_table(state8);
			break;
		case 1:
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_columns(state64);
			inv_mix_rows(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_rows(state64);
			inv_mix_columns(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			break;
		case 2:
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_rows(state64);
			inv_mix_columns(state64);
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_rows(state64);
			inv_mix_columns(state64);
			break;
		default:
			AddKey((uint64_t*)state64, (uint64_t*)key, keysize/sizeof(uint64_t));
			inv_mix_columns(state64);
			inv_mix_rows(state64);
			inv_mix_columns(state64);
			inv_mix_columns(state64);
			break;


		}  //  switch ( ks % (r+1) )


	}  //  for ( int r = Nr; r >= 0; r-- )
	DEBUGGOOD("Decrypted\n");


	// (void)data;
	(void)data_size;
	// (void)test;
	return 0;


}  //  static int nyx_decrypt(uint8_t *data, int data_size, uint8_t *key, int keysize)


static int block_init(uint8_t *key, int keysize, PCIPHER_BLOCK_STATE pCipherBlockState)


{


	DEBUGSTATUS("Initializing nyx.\n");
	pCipherBlockState->key = key;
	pCipherBlockState->keysize = keysize;
	return 0;


}  //  static int block_init(uint8_t *key, int keysize, PCIPHER_BLOCK_STATE pCipherBlockState)


static int block_encrypt(uint8_t *data, int data_size, PCIPHER_BLOCK_STATE pCipherBlockState)


{


	return nyx_encrypt(data, data_size, pCipherBlockState->key, pCipherBlockState->keysize);


}  //  static int block_encrypt(uint8_t *data, int data_size, PCIPHER_BLOCK_STATE pCipherBlockState)


static int block_decrypt(uint8_t *data, int data_size, PCIPHER_BLOCK_STATE pCipherBlockState)


{


	return nyx_decrypt(data, data_size, pCipherBlockState->key, pCipherBlockState->keysize);


}  //  static int block_decrypt(uint8_t *data, int data_size, PCIPHER_BLOCK_STATE pCipherBlockState)


static int block_destructor(PCIPHER_BLOCK_STATE pCipherBlockState)


{


	(void)pCipherBlockState;
	return 0;


}  //  static int block_destructor(PCIPHER_BLOCK_STATE pCipherBlockState)


#define MODULE_NAME NYX
#define BLOCK_SIZE 128


#include <block_common.c>

