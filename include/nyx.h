#ifndef NYX_H
#define NYX_H
#include <mycrypto.h>
// #include <block_base.h>


#define PUCHAR unsigned char*


#ifdef DEBUG
#define CSI "\033["
#define CODETOCHARS(code) CSI code "m"
#define GREEN CODETOCHARS("32")
#define YELLOW CODETOCHARS("33")
#define RED CODETOCHARS("31")
#define RESET CODETOCHARS("39")


#define DEBUGGOOD(...) printf(GREEN"[DEBUG:GOOD:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#define DEBUGSTATUS(...) printf(YELLOW"[DEBUG:STATUS:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#define DEBUGBAD(...) printf(RED"[DEBUG:BAD:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#define PRINT_HEX( b, l )                               \
	printf( #b "[%ld] = { ", l );                        \
	for ( long unsigned int i = 0 ; i < l; i++ )                      \
	{                                                   \
		if ( i ) \
			printf(", "); \
		if ( (i % 16) == 0 ) \
			printf("\n\t");        \
		printf( "0x%02x", ( (PUCHAR)b ) [ i ] );      \
	}                                                   \
	puts( "\n}" );
#else 
#define DEBUGGOOD(...)
#define DEBUGSTATUS(...)
#define DEBUGBAD(...)
#define PRINT_HEX( b, l )
#endif


typedef uint8_t STATE_8_BIT[4][32];
typedef uint64_t STATE_64_BIT[4][4];



typedef struct


{


	int keysize;
	uint8_t *key;


} NYX_CIPHER, *PNYX_CIPHER;



int nyx_block_init(uint8_t *key, int keysize, PNYX_CIPHER pNyxCipher);
int nyx_block_encrypt(uint8_t *data, int data_size, PNYX_CIPHER pNyxCipher);
int nyx_block_decrypt(uint8_t *data, int data_size, PNYX_CIPHER pNyxCipher);
int nyx_block_destructor(PNYX_CIPHER pNyxCipher);


int nyx_encrypt(uint8_t *data, int data_size, uint8_t *key, int keysize);
int nyx_decrypt(uint8_t *data, int data_size, uint8_t *key, int keysize);
// void sub_table(STATE_8_BIT *state8);


#define BLOCK_SIZE 128


#endif

