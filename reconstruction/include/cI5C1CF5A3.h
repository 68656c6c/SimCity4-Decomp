#ifndef SC4_CI5C1CF5A3_H
#define SC4_CI5C1CF5A3_H

#include "gzcom.h"

class cFreshCell;

class cI5C1CF5A3 : public cIGZUnknown
{
public:
	virtual cFreshCell *GetCellData(int32_t x, int32_t y, uint32_t) = 0;
};

#endif
