#ifndef SC4_CFILEBROWSERFIELD_H
#define SC4_CFILEBROWSERFIELD_H

#include "gzcom.h"

class cIGZFont;

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

#endif
