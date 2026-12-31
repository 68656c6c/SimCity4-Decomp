#ifndef SC4_CGRIDMATRIXB_H
#define SC4_CGRIDMATRIXB_H

#include "cGridRowsB.h"

struct cGridMatrixB
{
	~cGridMatrixB() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows();     // 0x009AB5EA
	cGridRowsB rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

#endif
