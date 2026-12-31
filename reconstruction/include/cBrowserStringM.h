#ifndef SC4_CBROWSERSTRINGM_H
#define SC4_CBROWSERSTRINGM_H

#include "gzcom.h"

struct cBrowserStringM
{
	cBrowserStringM() { Construct(); }
	uint8_t data[0x14];
	void Construct();   // 0x00578390
};

#endif
