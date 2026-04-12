#include <SHA256.hpp>

unsigned char *sha256HashInput(unsigned char *hash, int hash_size)


{


	assert(hash_size >= SHA256_BLOCK_SIZE);
	// *in = malloc(0);
	BYTE buf[1024];
	int buf_i = 0;
	SHA256_CTX sha256Ctx;

	sha256_init(&sha256Ctx);


	for ( int i = 0;; i++ )


	{


		if ( buf_i >= sizeof(buf) )


		{


			sha256_update(&sha256Ctx, buf, buf_i);
			buf_i = 0;

		}  //  if ( buf_i == sizeof(buf) )


		int c = getchar();
		if ( c == EOF )


		{


			break;


		}  //  if ( c == '\n' )
		

		buf[buf_i] = c;
		buf_i++;


	}  //  for ( int i = 0;; i++ )


	if ( buf_i )
	

	{


		sha256_update(&sha256Ctx, buf, buf_i);


	}  //  if ( buf_i )


	sha256_final(&sha256Ctx, hash);


	return hash;


}  //  int sha256HashInput(char *hash, int hash_size)



int main(int argc, char** argv)


{


	// BYTE *message;
	// size_t message_size;
	// char message[32];
	printf("Enter the message to hash: ");
	unsigned char hash[SHA256_BLOCK_SIZE];
	sha256HashInput(hash, sizeof(hash));
	for ( int i = 0; i<sizeof(hash); i++ )
		printf("%.2X", hash[i]);
	return 0;
	// sha256Hexdigest(message, message_size, hash, sizeof(hash));
	// printf("%s", hash);
	// free(message);


}  //  int main(int argc, char** argv)

