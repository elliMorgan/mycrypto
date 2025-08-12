#include <modesofoperation.h>


int CBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *iv, int iv_size, PCBC_CIPHER *ppCbcCipher)


{


	DEBUGSTATUS("Initializing CBC\n");


	if ( pBaseCipher->block_len != iv_size )


	{
	
	
		DEBUGBAD("Invalid IV length.\n");
		return INVALID_IV_LENGTH;
	

	}


	*ppCbcCipher = calloc(1, sizeof(CBC_CIPHER));
	if ( *ppCbcCipher == NULL )


	{



		DEBUGBAD("Memory error");
		return INVALID_MEMORY;


	}  //  if ( *ppCbcCipher == NULL )
	DEBUGSTATUS("Created memory for CBC cipher\n");

	(*ppCbcCipher)->pBlockBaseCipher = pBaseCipher;
	memcpy((*ppCbcCipher)->iv, iv, iv_size);
	DEBUGGOOD("Initialized CBC (%d block length)\n", (*ppCbcCipher)->pBlockBaseCipher->block_len);


	return 0;





}  //  int CBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *iv, int iv_size, PCBC_CIPHER *ppCbcCipher)


int CBC_encrypt(uint8_t *data, int datasize, PCBC_CIPHER pCbcCipher)


{


	DEBUGSTATUS("Encrypting with CBC(block size %d bytes)\n", pCbcCipher->pBlockBaseCipher->block_len);
	uint8_t iv[MAX_BLOCK_LENGTH];
	DEBUGSTATUS("Copying IV (%d bytes)\n", pCbcCipher->pBlockBaseCipher->block_len);
	memcpy(iv, pCbcCipher->iv, pCbcCipher->pBlockBaseCipher->block_len);


	if ( ( datasize % ( pCbcCipher->pBlockBaseCipher->block_len ) ) )
		return INVALID_DATALENGTH;



	for ( int i = 0; i < datasize; i+=pCbcCipher->pBlockBaseCipher->block_len )


	{


		for ( int j = 0; j < pCbcCipher->pBlockBaseCipher->block_len; j++ )
			data[j]^=iv[j];
		int result = pCbcCipher->pBlockBaseCipher->encrypt(pCbcCipher->pBlockBaseCipher, data, pCbcCipher->pBlockBaseCipher->block_len);
		if ( result )
			return result;
		memcpy(iv, data, pCbcCipher->pBlockBaseCipher->block_len);
		data+=pCbcCipher->pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i < datasize; i+=pCbcCipher->pBlockBaseCipher )


	return 0;


}  //  int CBC_encrypt(uint8_t *data, int datasize, PCBC_CIPHER pCbcCipher)




int CBC_decrypt(uint8_t *data, int datasize, PCBC_CIPHER pCbcCipher)


{


	DEBUGSTATUS("Decrypting with CBC(block size %d bytes)\n", pCbcCipher->pBlockBaseCipher->block_len);
	uint8_t iv[MAX_BLOCK_LENGTH];
	DEBUGSTATUS("Copying IV (%d bytes)\n", pCbcCipher->pBlockBaseCipher->block_len);
	memcpy(iv, pCbcCipher->iv, pCbcCipher->pBlockBaseCipher->block_len);


	if ( ( datasize % ( pCbcCipher->pBlockBaseCipher->block_len ) ) )
		return INVALID_DATALENGTH;



	for ( int i = 0; i < datasize; i+=pCbcCipher->pBlockBaseCipher->block_len )


	{


		uint8_t tmp[MAX_BLOCK_LENGTH];
		memcpy(tmp, data, pCbcCipher->pBlockBaseCipher->block_len);
		int result = pCbcCipher->pBlockBaseCipher->decrypt(pCbcCipher->pBlockBaseCipher, data, pCbcCipher->pBlockBaseCipher->block_len);
		if ( result )
			return result;
		for ( int j = 0; j < pCbcCipher->pBlockBaseCipher->block_len; j++ )
			data[j]^=iv[j];
		memcpy(iv, tmp, pCbcCipher->pBlockBaseCipher->block_len);
		data+=pCbcCipher->pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i < datasize; i+=pCbcCipher->pBlockBaseCipher )


	return 0;


}  //  int CBC_decrypt(uint8_t *data, int datasize, PLBC_CIPHER pCbcCipher)


int CBC_destructor(PCBC_CIPHER pCbcCipher)


{


	DEBUGSTATUS("Destroying CBC\n");
	pCbcCipher->pBlockBaseCipher->destructor(pCbcCipher->pBlockBaseCipher);
	free(pCbcCipher);
	return 0;


}  //  int CBC_destructor(PLBC_CIPHER pCbcCipher)

