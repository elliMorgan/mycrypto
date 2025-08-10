#ifndef UTILS_H
#define UTILS_H


#include <mycrypto.h>


#define PASTE(x, y) x##y
#define PASTE2(x, y) PASTE(x, y)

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


#endif


