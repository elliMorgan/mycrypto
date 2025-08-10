#ifndef NYX_H
#define NYX_H
#include <mycrypto.h>
// #include <block_base.h>


typedef uint8_t STATE_8_BIT[4][32];
typedef uint64_t STATE_64_BIT[4][4];



// int nyx_block_init(uint8_t *key, int keysize, PNYX_CIPHER pNyxCipher);
// int nyx_block_encrypt(uint8_t *data, int data_size, PNYX_CIPHER pNyxCipher);
// int nyx_block_decrypt(uint8_t *data, int data_size, PNYX_CIPHER pNyxCipher);
// int nyx_block_destructor(PNYX_CIPHER pNyxCipher);


// int nyx_encrypt(uint8_t *data, int data_size, uint8_t *key, int keysize);
// int nyx_decrypt(uint8_t *data, int data_size, uint8_t *key, int keysize);
// void sub_table(STATE_8_BIT *state8);
int NYX_start_operation(uint8_t *key, int keylen, PBLOCK_BASE_CIPHER *ppResult);
int NYX_encrypt(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *data, int datalen);
int NYX_decrypt(PBLOCK_BASE_CIPHER pBlockBaseCipher, uint8_t *data, int datalen);
int NYX_stop_operation(PBLOCK_BASE_CIPHER pBlockBaseCipher);


#define BLOCK_SIZE 128


#endif

