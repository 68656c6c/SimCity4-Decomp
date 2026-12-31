#ifndef SC4_CGRIDFORMAT_H
#define SC4_CGRIDFORMAT_H

#include "cGridFormatBase.h"

// (the format of one grid row/column/cell: 0x28 bytes, constructor 0x009A5BF2
struct cGridFormat : public cGridFormatBase
{
	cGridFormat();   // 0x009A5C36
	cGridFormat(const cGridFormat &src);   // 0x009A5C4A
	int16_t w24, w26;
};

#endif
