#ifndef SC4_CGRIDMATRIXA_H
#define SC4_CGRIDMATRIXA_H

#include "cGridRowsA.h"
#include "gzcom.h"

struct cGridMatrixA
{
	cGridMatrixA();   // 0x009ABB63
	~cGridMatrixA() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows();     // 0x009AB5C1
	cGridRowsA rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

#endif
