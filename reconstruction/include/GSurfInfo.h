#ifndef SC4_GSURFINFO_H
#define SC4_GSURFINFO_H

struct GSurfInfo
{
	int format;
	unsigned bits;
	GSurfInfo(unsigned v);   // 0x0044A490
	GSurfInfo() {}
};

#endif
