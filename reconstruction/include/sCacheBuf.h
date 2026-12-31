#ifndef SC4_SCACHEBUF_H
#define SC4_SCACHEBUF_H

struct sCacheBuf
{
	sCacheBuf(char *d, unsigned n) { refs = 0; data = d; size = n; }
	char *data;
	unsigned size;
	unsigned short refs;
	unsigned Release();   // 0x008FC3C3
};

#endif
