#ifndef SC4_CIGZWINPROCFILTERW32_H
#define SC4_CIGZWINPROCFILTERW32_H
// cIGZWinProcFilterW32, from src/game/cGZCanvasW32/SUB12270351_0098C6F0_MU.cpp.
#include "gzcom.h"

class cIGZWinProcFilterW32 : public cIGZUnknown
{
public:
	virtual LRESULT FilterMessage(HWND h, UINT msg, WPARAM wp, LPARAM lp, bool *handled) = 0;
};

#endif
