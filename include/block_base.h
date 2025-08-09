#ifndef BLOCK_BASE_H
#define BLOCK_BASE_H
#include <mycrypto.h>


typedef int (*CipherOperation)(uint8_t *data, int data_size, void**);


typedef struct


{


	CipherOperation encrypt;
	CipherOperation decrypt;
	int (*destructor)(void**);
	void **state;


}BLOCK_BASE_CIPHER, *PBLOCK_BASE_CIPHER;


#endif

