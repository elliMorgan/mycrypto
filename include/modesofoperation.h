#ifndef MODESOFOPERATION_H
#define MODESOFOPERATION_H
#include <mycrypto.h>


// typedef void(Encrypt)();


typedef struct


{


	uint8_t iv[128];
	int keysize;
	uint8_t *key;
	PBLOCK_BASE_CIPHER *pBaseCipher;


}LBC_CIPHER, *PLBC_CIPHER;



int LBC_init(PBLOCK_BASE_CIPHER pBaseCipher, uint8_t *key, int keysize, uint8_t *iv, int iv_size, PLBC_CIPHER pLbcCipher);
int LBC_encrypt();
int CBC_decrypt();
int LBC_encrypt();
int LBC_decrypt();

#endif

