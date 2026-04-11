#include <SHA256.hpp>


int InputToBuf(void** in, size_t* innmemb)


{


	if ( *in || *innmemb )
		return -1;
	*in = malloc(0);
	char buf[1024];
	int buf_i = 0;


	for ( int i = 0;; i++ )


	{


		if ( buf_i >= sizeof(buf) )


		{


			int t = *innmemb;
			*innmemb+=buf_i;
			realloc(*in, *innmemb);
			memcpy((unsigned char*)(*in) + t, buf, buf_i);
			buf_i = 0;

		}  //  if ( buf_i == sizeof(buf) )


		int c = getchar();
		if ( c == '\n' )


		{


			buf[buf_i] = '\0';
			break;


		}  //  if ( c == '\n' )
		

		buf[buf_i] = c;
		buf_i++;


	}  //  for ( int i = 0;; i++ )


	if ( buf_i )
	

	{


		int t = *innmemb;
		*innmemb+=buf_i;
		realloc(*in, *innmemb);
		memcpy((unsigned char*)(*in) + t, buf, buf_i);


	}  //  if ( buf_i )


	return 1;


}  //  int InputToBuf(void** in, size_t* innmemb, size_t size)

