#ifndef SC4_CRZSIZE_H
#define SC4_CRZSIZE_H
// cRZSize: a width and a height. The name is that of the Mac build (cGZWinHTML::GetDocumentSize, cGZWinScrollbar2::GetMinimumSize);
// the names of the fields are ours. No constructor: 0x0052CC50 does not match with one.
#include "gzcom.h"

struct cRZSize
{
	int32_t width;
	int32_t height;
};

#endif
