#include <mycrypto.h>


#define CIPHER_STATE_TYPE PASTE2(MODULE_NAME, _State)
#define PCIPHER_STATE_TYPE PASTE2(P, CIPHER_STATE_TYPE)
#define CIPHER_ENCRYPT PASTE2(MODULE_NAME, _encrypt)
#define CIPHER_DECRYPT PASTE2(MODULE_NAME, _decrypt)
#define CIPHER_START_OPERATION PASTE2(MODULE_NAME, _start_operation)
#define CIPHER_STOP_OPERATION PASTE2(MODULE_NAME, _stop_operation)


typedef struct 
{
	BLOCK_BASE_CIPHER blockBaseCipher;
	CIPHER_BLOCK_STATE cipherBlockState;
} CIPHER_STATE_TYPE, *PCIPHER_STATE_TYPE;


int CIPHER_START_OPERATION(uint8_t *key, int keylen, PBLOCK_BASE_CIPHER *ppResult)


{


	DEBUGSTATUS("Initializing cipher.\n");
	PCIPHER_STATE_TYPE *pCipherStateType = (PCIPHER_STATE_TYPE*)ppResult;
	PBLOCK_BASE_CIPHER blockBaseCipherPtr;

	*ppResult = calloc(1, sizeof(CIPHER_STATE_TYPE));

	blockBaseCipherPtr = &((*pCipherStateType)->blockBaseCipher);
	blockBaseCipherPtr->encrypt = &CIPHER_ENCRYPT;
	blockBaseCipherPtr->decrypt = &CIPHER_DECRYPT;
	blockBaseCipherPtr->destructor = &CIPHER_STOP_OPERATION;
	blockBaseCipherPtr->block_len = BLOCK_SIZE;
	int r = block_init(key, keylen, &(*((PCIPHER_STATE_TYPE*)ppResult))->cipherBlockState);
	return r;


}  //  int CIPHER_START_OPERATION(uint8_t *key, int keylen, PCIPHER_STATE_TYPE *ppResult)


int CIPHER_ENCRYPT(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *data, int datalen)


{


	DEBUGSTATUS("Encrypting\n");
	for ( int i = 0; i<datalen; i+=pBlockBaseCipher->block_len )


	{


		DEBUGSTATUS("Encrypting block %d\n", (i/pBlockBaseCipher->block_len)+1);
		int r;
		if((r=block_encrypt(data, pBlockBaseCipher->block_len, &((PCIPHER_STATE_TYPE)pBlockBaseCipher)->cipherBlockState)))
			return r;
		data+=pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i<datalen; i+=pBlockBaseCipher->block_len )


	DEBUGGOOD("Encrypted\n");


	return 0;


}  //  int CIPHER_ENCRYPT(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *in, uint8_t *out, int datalen)


int CIPHER_DECRYPT(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *data, int datalen)


{


	DEBUGGOOD("Decrypting\n");


	for ( int i = 0; i<datalen; i+=pBlockBaseCipher->block_len )


	{


		int r;
		if((r=block_decrypt(data, pBlockBaseCipher->block_len, &((PCIPHER_STATE_TYPE)pBlockBaseCipher)->cipherBlockState)))
			return r;
		data+=pBlockBaseCipher->block_len;


	}  //  for ( int i = 0; i<datalen; i+=pBlockBaseCipher->block_len )


	DEBUGGOOD("Decrypted\n");


	return 0;


}  //  int CIPHER_DECRYPT(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *in, uint8_t *out, int datalen)


int CIPHER_STOP_OPERATION(PBLOCK_BASE_CIPHER pBlockBaseCipher)


{


	DEBUGSTATUS("Destroying cipher.\n");
	int r = block_destructor(&(((PCIPHER_STATE_TYPE)pBlockBaseCipher)->cipherBlockState));
	free(pBlockBaseCipher);
	return r;


}  //  int CIPHER_STOP_OPERATION(PBLOCK_BASE_CIPHER pBlockBaseCipher)

