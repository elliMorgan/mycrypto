#include <mycrypto.h>


static uint8_t lbc_data_table[] = {0x35, 0x2c, 0x90, 0xba, 0x29, 0xaa, 0x96, 0x46, 0x83, 0x1, 0xdb, 0x56, 0x51, 0xcd, 0x43, 0xc8, 0x11, 0x6d, 0xb7, 0x8a, 0x7c, 0x30, 0x86, 0x63, 0x64, 0x6, 0x4d, 0xb2, 0x6c, 0xfb, 0xb6, 0x25, 0xee, 0x65, 0x89, 0x79, 0xf6, 0xa5, 0x2, 0xec, 0x3b, 0x48, 0xad, 0xa9, 0xb8, 0xfd, 0x17, 0x1a, 0xbb, 0x80, 0x72, 0x42, 0xf2, 0x38, 0x14, 0x26, 0x49, 0x2f, 0x40, 0xc5, 0xb9, 0xae, 0xed, 0x75, 0x27, 0xe4, 0xe5, 0x85, 0x9d, 0x36, 0xca, 0x8d, 0x84, 0x87, 0x41, 0x5c, 0xa, 0x21, 0xfa, 0x50, 0x58, 0xd4, 0x93, 0x2d, 0xaf, 0xc2, 0x76, 0xa8, 0x91, 0xea, 0x6b, 0xbc, 0xd7, 0x20, 0xe2, 0x88, 0xf7, 0x1f, 0x57, 0x2e, 0xc0, 0x8c, 0xb5, 0x9, 0x52, 0x1c, 0xb0, 0x32, 0x3d, 0x92, 0x4e, 0x6a, 0x1e, 0xbe, 0x8, 0xd2, 0x33, 0xdf, 0xb3, 0xab, 0x9c, 0x68, 0x70, 0x6f, 0x16, 0xa0, 0x9e, 0x5a, 0xef, 0xc7, 0xd, 0x4, 0xa6, 0xce, 0x69, 0xda, 0xf, 0x74, 0xf1, 0xe7, 0x15, 0xa4, 0xb, 0xc3, 0x7b, 0x82, 0xdd, 0x78, 0x7d, 0x5d, 0x5e, 0x12, 0x97, 0x9f, 0x3a, 0x53, 0x4c, 0x55, 0xeb, 0xb1, 0x0, 0x2a, 0x8e, 0xfe, 0x18, 0x23, 0x94, 0xd0, 0xa3, 0x31, 0x4a, 0x62, 0x4b, 0x19, 0xc6, 0x39, 0x1d, 0xf3, 0xf5, 0x37, 0x9b, 0xac, 0x7f, 0xbf, 0xff, 0xe6, 0xe3, 0x44, 0x5f, 0x13, 0x45, 0x3c, 0xc1, 0xd3, 0xcb, 0xfc, 0xbd, 0xf0, 0xd5, 0x54, 0xdc, 0x71, 0xb4, 0x95, 0x10, 0x73, 0xe0, 0xc9, 0xcf, 0x1b, 0x99, 0xa7, 0x77, 0xd8, 0x24, 0x8b, 0x7e, 0xe1, 0xe8, 0xf9, 0xd6, 0x5, 0x66, 0xd1, 0xc4, 0x6e, 0xde, 0xcc, 0x2b, 0x3e, 0x22, 0xd9, 0x7, 0xa1, 0xa2, 0x7a, 0xf8, 0x9a, 0x3, 0xe, 0x59, 0x81, 0x4f, 0x67, 0x28, 0x60, 0x5b, 0x8f, 0xf4, 0xc, 0x34, 0x98, 0x47, 0xe9, 0x61, 0x3f};


int LBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *iv, int iv_size, PLBC_CIPHER *ppLbcCipher)


{


	DEBUGSTATUS("Initializing LBC\n");
	if ( pBaseCipher->block_len != iv_size )


	{
	
	
		DEBUGBAD("Invalid IV length.\n");
		return INVALID_IV_LENGTH;
	

	}


	*ppLbcCipher = calloc(1, sizeof(LBC_CIPHER));
	if ( *ppLbcCipher == NULL )


	{



		DEBUGBAD("Memory error");
		return INVALID_MEMORY;


	}  //  if ( *ppLbcCipher == NULL )


	(*ppLbcCipher)->pBlockBaseCipher = pBaseCipher;
	memcpy((*ppLbcCipher)->iv, iv, iv_size);
	return 0;


}  //  int LBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *key, int keysize, uint8_t *iv, int iv_size, PLBC_CIPHER *ppLbcCipher)


int LBC_encrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher)


{


	// (void)data;
	// (void)datasize;
	// (void)pLbcCipher;


	DEBUGSTATUS("Encrypting with LBC(block size %d bytes)\n", pLbcCipher->pBlockBaseCipher->block_len);
	uint8_t iv[128];
	DEBUGSTATUS("Copying IV (%d bytes)\n", pLbcCipher->pBlockBaseCipher->block_len);
	memcpy(iv, pLbcCipher->iv, pLbcCipher->pBlockBaseCipher->block_len);


	if ( ( datasize % ( pLbcCipher->pBlockBaseCipher->block_len ) ) )
		return INVALID_DATALENGTH;


	for ( int i = 0; i < datasize; i+=( pLbcCipher->pBlockBaseCipher->block_len ) )


	{


		DEBUGSTATUS("Xoring LBC data table\n");
		for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )


		{


			lbc_data_table[j]^=iv[(2*j)%(pLbcCipher->pBlockBaseCipher->block_len)];


		}  //  for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )


		DEBUGSTATUS("Xored LBC data table.\n");


		for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )
			data[j%(pLbcCipher->pBlockBaseCipher->block_len)]^=lbc_data_table[j];


		DEBUGSTATUS("Xored data.\n");


		int result = pLbcCipher->pBlockBaseCipher->encrypt(pLbcCipher->pBlockBaseCipher, data, pLbcCipher->pBlockBaseCipher->block_len);


		DEBUGSTATUS("Encrypted block.\n");


		if ( result )
			return result;


		memcpy(iv, data, pLbcCipher->pBlockBaseCipher->block_len);
		data+=pLbcCipher->pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i < datasize; i+=( pLbcCipher->pBlockBaseCipher->block_len ) )





	return 0;


}  //  int LBC_encrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher)




int LBC_decrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher)


{


	DEBUGSTATUS("Decrypting with LBC\n");
	uint8_t iv[128];
	memcpy(iv, pLbcCipher->iv, pLbcCipher->pBlockBaseCipher->block_len);


	if ( ( datasize % ( pLbcCipher->pBlockBaseCipher->block_len ) ) )
		return INVALID_DATALENGTH;


	for (  int i = 0; i < datasize; i+=( pLbcCipher->pBlockBaseCipher->block_len ) )


	{


		int result = pLbcCipher->pBlockBaseCipher->decrypt(pLbcCipher->pBlockBaseCipher, data, pLbcCipher->pBlockBaseCipher->block_len);


		DEBUGSTATUS("Decrypted block.\n");


		if ( result )
			return result;


		DEBUGSTATUS("Xoring LBC data table\n");
		for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )


		{


			lbc_data_table[j]^=iv[(2*j)%(pLbcCipher->pBlockBaseCipher->block_len)];


		}  //  for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )


		DEBUGSTATUS("Xored LBC data table.\n");


		for ( long unsigned int j = 0; j < sizeof(lbc_data_table); j++ )
			data[j%(pLbcCipher->pBlockBaseCipher->block_len)]^=lbc_data_table[j];


		DEBUGSTATUS("Xored data.\n");


		memcpy(iv, data, pLbcCipher->pBlockBaseCipher->block_len);
		data+=pLbcCipher->pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i < datasize; i+=( pLbcCipher->pBlockBaseCipher->block_len ) )


	return 0;


}  //  int LBC_decrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher)


int LBC_destructor(PLBC_CIPHER pLbcCipher)


{


	DEBUGSTATUS("Destroying LBC\n");
	pLbcCipher->pBlockBaseCipher->destructor(pLbcCipher->pBlockBaseCipher);
	free(pLbcCipher);
	return 0;


}  //  int LBC_destructor(PLBC_CIPHER pLbcCipher)

