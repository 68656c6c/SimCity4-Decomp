#ifndef SC4_CSC4VIEW3DWIN_H
#define SC4_CSC4VIEW3DWIN_H

// cSC4View3DWin: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cGZWin.h"
#include "cIGZWinMessageFilter.h"
#include "cISC4View3DWin.h"

class cSC4View3DWin : public cISC4View3DWin, public cIGZMessageTarget2, public cIGZWinMessageFilter, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007E5630
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
