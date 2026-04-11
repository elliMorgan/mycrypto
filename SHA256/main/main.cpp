#include <SHA256.hpp>

int main(int argc, char** argv)


{


	BYTE *message;
	size_t message_size;
	printf("Enter the message to hash: ");
	InputToBuf((void**)&message, &message_size);
	char hash[SHA256_BLOCK_SIZE*2];
	sha256Hexdigest(message, message_size, hash, sizeof(hash));
	printf("%s", hash);
	free(message);


}  //  int main(int argc, char** argv)

