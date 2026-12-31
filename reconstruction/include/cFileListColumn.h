#ifndef SC4_CFILELISTCOLUMN_H
#define SC4_CFILELISTCOLUMN_H

#include "gzcom.h"

// (one column of the file list: 12 bytes)
struct cFileListColumn
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

#endif
