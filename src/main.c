#include <nyx.h>


int test()


{


	uint64_t n1 = 0x4096;
	uint64_t n2 = 0x2048;
	printf("%ld*%ld=%ld", n1, n2, gmul(n1, n2));
	return 0;


}  //  int test()


int main(int argc, char** argv)


{


	(void)argc;
	(void)argv;


	if ( !test() )


	{


		printf("Test succeeded.");


	}  //  if ( test() )


	else


	{


		printf("Test failed.");


	}  //  else


}  //  int main(int argc, char** argv)


