#ifndef SC4_CGZWINFOLDERROW_H
#define SC4_CGZWINFOLDERROW_H

#include <list>
#include "cGZWin.h"
#include "cTabEntryP.h"

class cIGZSizedT;
class cISelT;

class cGZWinFolderRow : public cGZWin
{
public:
	bool Init();                          // 0x009D6E93
	bool GZPaint();                          // 0x009D72DD
	bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZSizedT *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

#endif
