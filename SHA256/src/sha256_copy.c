#include <modesofoperation.h>

int SHA256_Init(SHA256_CTX *c)


{
    

    memset(c, 0, sizeof(*c));
    c->h[0] = 0x6a09e667UL;
    c->h[1] = 0xbb67ae85UL;
    c->h[2] = 0x3c6ef372UL;
    c->h[3] = 0xa54ff53aUL;
    c->h[4] = 0x510e527fUL;
    c->h[5] = 0x9b05688cUL;
    c->h[6] = 0x1f83d9abUL;
    c->h[7] = 0x5be0cd19UL;
    c->md_len = SHA256_DIGEST_LENGTH;
    return 1;


}  //  int SHA256_Init(SHA256_CTX *c)


#  define HOST_c2l(c,l)  (l =(((unsigned long)(*((c)++)))<<24),          \
                         l|=(((unsigned long)(*((c)++)))<<16),          \
                         l|=(((unsigned long)(*((c)++)))<< 8),          \
                         l|=(((unsigned long)(*((c)++)))    )           )
#  define HOST_l2c(l,c)  (*((c)++)=(unsigned char)(((l)>>24)&0xff),      \
                         *((c)++)=(unsigned char)(((l)>>16)&0xff),      \
                         *((c)++)=(unsigned char)(((l)>> 8)&0xff),      \
                         *((c)++)=(unsigned char)(((l)    )&0xff),      \
                         l)
# define ROTATE(a,n)     (((a)<<(n))|(((a)&0xffffffff)>>(32-(n))))
# ifndef Sigma0
#  define Sigma0(x)       (ROTATE((x),30) ^ ROTATE((x),19) ^ ROTATE((x),10))
# endif
# ifndef Sigma1
#  define Sigma1(x)       (ROTATE((x),26) ^ ROTATE((x),21) ^ ROTATE((x),7))
# endif
# ifndef sigma0
#  define sigma0(x)       (ROTATE((x),25) ^ ROTATE((x),14) ^ ((x)>>3))
# endif
# ifndef sigma1
#  define sigma1(x)       (ROTATE((x),15) ^ ROTATE((x),13) ^ ((x)>>10))
# endif
# ifndef Ch
#  define Ch(x,y,z)       (((x) & (y)) ^ ((~(x)) & (z)))
# endif
# ifndef Maj
#  define Maj(x,y,z)      (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
# endif


static void sha256_block_data_order(SHA256_CTX *ctx, const void *in,
									size_t num)


{


	unsigned MD32_REG_T a, b, c, d, e, f, g, h, s0, s1, T1, T2;
	SHA_LONG X[16], l;
	int i;
	const unsigned char *data = in;


	while (num--) 


	{

		a = ctx->h[0];
		b = ctx->h[1];
		c = ctx->h[2];
		d = ctx->h[3];
		e = ctx->h[4];
		f = ctx->h[5];
		g = ctx->h[6];
		h = ctx->h[7];


		for (i = 0; i < 16; i++) 


		{


			(void)HOST_c2l(data, l);
			T1 = X[i] = l;
			T1 += h + Sigma1(e) + Ch(e, f, g) + K256[i];
			T2 = Sigma0(a) + Maj(a, b, c);
			h = g;
			g = f;
			f = e;
			e = d + T1;
			d = c;
			c = b;
			b = a;
			a = T1 + T2;


		}  //  for (i = 0; i < 16; i++) 


		for (; i < 64; i++) 


		{


			s0 = X[(i + 1) & 0x0f];
			s0 = sigma0(s0);
			s1 = X[(i + 14) & 0x0f];
			s1 = sigma1(s1);

			T1 = X[i & 0xf] += s0 + s1 + X[(i + 9) & 0xf];
			T1 += h + Sigma1(e) + Ch(e, f, g) + K256[i];
			T2 = Sigma0(a) + Maj(a, b, c);
			h = g;
			g = f;
			f = e;
			e = d + T1;
			d = c;
			c = b;
			b = a;
			a = T1 + T2;


		}  //  for (; i < 64; i++) 

		ctx->h[0] += a;
		ctx->h[1] += b;
		ctx->h[2] += c;
		ctx->h[3] += d;
		ctx->h[4] += e;
		ctx->h[5] += f;
		ctx->h[6] += g;
		ctx->h[7] += h;

	}  //  while (num--) 


}  //  static void sha256_block_data_order(SHA256_CTX *ctx, const void *in, size_t num)


static void sha256_update(SHA256_CTX *c, const void *data, size_t len)


{
	const unsigned char *ptr = data;
	size_t res;

	if ((res = c->num)) 


	{
		res = SHA256_CBLOCK - res;
		if (len < res)
			res = len;
		sha256_update(c, ptr, res);
		ptr += res;
		len -= res;


	}  //  if ((res = c->num)) 

	res = len % SHA256_CBLOCK;
	len -= res;

	if (len) 


	{
		sha256_block_data_order(c, ptr, len / SHA256_CBLOCK);

		ptr += len;
		c->Nh += (unsigned int)(len >> 29);
		c->Nl += (unsigned int)(len <<= 3);
		if (c->Nl < (unsigned int)len)
			c->Nh++;


	}  //  if (len) 


	if (res)
		sha256_update(c, ptr, res);


}  //  static void sha256_update(SHA256_CTX *c, const void *data, size_t len)

