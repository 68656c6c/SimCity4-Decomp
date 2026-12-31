#ifndef SC4_CFILEBROWSERFIELDM_H
#define SC4_CFILEBROWSERFIELDM_H

#include "gzcom.h"

class cIGZFont;

struct cFileBrowserFieldM
{
	cFileBrowserFieldM();   // 0x009A5BF2
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

#endif
