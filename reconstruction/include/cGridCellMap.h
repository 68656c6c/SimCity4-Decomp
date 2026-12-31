#ifndef SC4_CGRIDCELLMAP_H
#define SC4_CGRIDCELLMAP_H

#include "gzcom.h"

struct cGridCellEntry;

// its object; each is a plain member function of the original)
struct cGridCellMap
{
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	int32_t Method9A9B9E(int32_t index);   // 0x009A9B9E
	int32_t GetCellRange(int32_t lo, int32_t hi, int32_t a, int32_t b, void *buffer);   // 0x009A92DB
	int32_t Method9A9B7D(int32_t index);   // 0x009A9B7D
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	bool InsertEntry(int32_t a, int32_t b, struct cGridCellEntry **entry, int32_t flag);   // 0x009AC157
	bool RemoveCell(int32_t a, int32_t b, void *out);   // 0x009AB6B4
	int32_t Method9A91D4(int32_t *p);   // 0x009A91D4
	int32_t Method9A917D(int32_t *p);   // 0x009A917D
	int32_t GetMaxUsedCol(int32_t *p);   // 0x009A9225
	int32_t Method9A91A6(int32_t *p);   // 0x009A91A6
};

#endif
