#ifndef MODESOFOPERATION_H
#define MODESOFOPERATION_H



typedef void(Encrypt)();


typedef struct


{


	uint8_t iv[128];
	int keysize;
	uint8_t *key;
	void** baseCipher;


}LBC_CIPHER, *PLBC_CIPHER;



int LBC_init(uint8_t *key, int keysize, uint8_t *iv, int iv_size);
int LBC_encrypt();
int CBC_decrypt();
int LBC_encrypt();
int LBC_decrypt();

#endif
