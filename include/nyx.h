#ifndef NYX_H
#define NYX_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <galois.h>

#define PUCHAR unsigned char*


#define PRINT_HEX( b, l )                               \
    printf( #b ": [%ld] [ ", l );                        \
    for ( long unsigned int i = 0 ; i < l; i++ )                      \
    {                                                   \
        printf( "%02x ", ( (PUCHAR)b ) [ i ] );      \
    }                                                   \
    puts( "]" );


typedef uint8_t STATE_8_BIT[4][32];
typedef uint64_t STATE_64_BIT[4][4];


int nyx_encrypt(uint8_t *data, int data_size);
int nyx_decrypt(uint8_t *data, int data_size);
void sub_table(STATE_8_BIT *state8);


#endif

