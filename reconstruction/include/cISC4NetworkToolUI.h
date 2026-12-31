#ifndef SC4_CISC4NETWORKTOOLUI_H
#define SC4_CISC4NETWORKTOOLUI_H
// cISC4NetworkToolUI (IID 0x8B54BE51): 17 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4View3DWin;

class cISC4NetworkToolUI : public cIGZUnknown
{
public:
	virtual bool Shutdown() = 0;   // slot 3
	virtual uint32_t ViewInputControlId() = 0;
	virtual uint32_t CursorId() = 0;
	virtual void PenWidth(int32_t &widthX, int32_t &widthZ) = 0;
	virtual void EnterUI() = 0;
	virtual void LeaveUI() = 0;
	virtual bool OnMouseDownL(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual bool OnMouseUpL(int32_t x, int32_t z, uint32_t modifiers) = 0;   // slot 10
	virtual bool OnMouseMove(int32_t x, int32_t z, uint32_t modifiers) = 0;
	virtual void CancelInput() = 0;
	virtual bool IsActive() = 0;
	virtual uint32_t DirectionalCursorBase() = 0;
	virtual int32_t LastDragDirection() = 0;
	virtual void AttachToView(cISC4View3DWin *view) = 0;
};

#endif
