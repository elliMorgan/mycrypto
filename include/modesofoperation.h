#ifndef MODESOFOPERATION_H
#define MODESOFOPERATION_H
#include <mycrypto.h>
#define MAX_BLOCK_LENGTH 128

// typedef void(Encrypt)();


typedef struct


{


	uint8_t iv[128];
	PBLOCK_BASE_CIPHER pBlockBaseCipher;


}LBC_CIPHER, *PLBC_CIPHER;


typedef struct


{


	uint8_t iv[128];
	PBLOCK_BASE_CIPHER pBlockBaseCipher;


}CBC_CIPHER, *PCBC_CIPHER;


int CBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *iv, int iv_size, PCBC_CIPHER *ppCbcCipher);
int CBC_encrypt(uint8_t *data, int datasize, PCBC_CIPHER pCbcCipher);
int CBC_decrypt(uint8_t *data, int datasize, PCBC_CIPHER pCbcCipher);
int CBC_destructor(PCBC_CIPHER pCbcCipher);


int LBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *iv, int iv_size, PLBC_CIPHER *ppLbcCipher);
int LBC_encrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher);
int LBC_decrypt(uint8_t *data, int datasize, PLBC_CIPHER pLbcCipher);
int LBC_destructor(PLBC_CIPHER pLbcCipher);

#endif

