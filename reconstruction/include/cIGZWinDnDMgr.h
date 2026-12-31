#ifndef SC4_CIGZWINDNDMGR_H
#define SC4_CIGZWINDNDMGR_H

#include "gzcom.h"

struct cDragData;
class cIGZBuffer;
class cIGZWin;
class cVarMem;

class cIGZWinDnDMgr : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool StartDrag(cDragData *data, bool pending) = 0;   // 5
	virtual bool CancelDrag() = 0;   // 6
	virtual bool Drop() = 0;   // 7
	virtual bool IsDragging() = 0;   // 8
	virtual cDragData *GetDragData() = 0;   // 9
	virtual void SetDragData(cDragData *data) = 0;   // 10
	virtual void CreateDragData(cDragData *out, uint32_t type, cVarMem &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask) = 0;   // 11
	virtual bool AddDropSourceProxyID(uint32_t id, cIGZWin *parent, bool add) = 0;   // 12
	virtual bool AddDropSourceProxy(cIGZWin *win, bool add) = 0;   // 13
};

#endif
