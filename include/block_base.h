#ifndef BLOCK_BASE_H
#define BLOCK_BASE_H
#include <mycrypto.h>

struct _BLOCK_BASE_CIPHER;
typedef int (*CipherOperation)(struct _BLOCK_BASE_CIPHER* pBlockBaseCipher, uint8_t *data, int data_size);
typedef int (*Destructor)(struct _BLOCK_BASE_CIPHER* pBlockBaseCipher);


typedef struct _BLOCK_BASE_CIPHER


{


	CipherOperation encrypt;
	CipherOperation decrypt;
	Destructor destructor;
	int block_len;
	// void **state;


}BLOCK_BASE_CIPHER, *PBLOCK_BASE_CIPHER;


#endif

