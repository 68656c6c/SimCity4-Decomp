#ifndef SC4_CGRIDFORMATBASE_H
#define SC4_CGRIDFORMATBASE_H

#include "gzcom.h"

// (a row/column/cell format: the font first; 0x24 bytes)
struct cGridFormatBase
{
	cGridFormatBase();   // 0x009A5BF2
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t wrap; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};

#endif
