#include "cIGZWin.h"
#include "cIGZWinMgr.h"
#include "cISC4View3DWin.h"
// cSC4ViewInputControlQuery_004C5BA0: hands the two queried objects to the query tip and shows it at the mouse, or hides it when
// neither has anything to show. Class and member names after submissions/match/004D4D70.cpp; the others are inferred.
cIGZWinMgr *RZGetWinMgr();                              // 0x00913C46
class cQueryObject_004C5BA0   // TODO(layout): names of the class and the slot
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual int GetTextCount();                     // +0x1c
};
struct cGZPoint_004C5BA0
{
	cGZPoint_004C5BA0(int pointX, int pointY) : x(pointX), y(pointY) {}
	int x, y;
};
class cQueryTip_004C5BA0   // TODO(layout): slot names
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual cIGZWin *GetWindow();                   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void SetFirstObject(cQueryObject_004C5BA0 *object);    // +0x18
	virtual void vfn_0x1c();
	virtual void SetSecondObject(cQueryObject_004C5BA0 *object);   // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void SetPosition(const cGZPoint_004C5BA0 &position);   // +0x3c
	// (inferred: the original reads y, then x, then the tip, and only then builds the point)
	void SetPosition(int x, int y) { SetPosition(cGZPoint_004C5BA0(x, y)); }
};
class cSC4ViewInputControlQuery_004C5BA0
{
public:
	void UpdateTip(cQueryObject_004C5BA0 *first, cQueryObject_004C5BA0 *second);
private:
	char pad_0x00[0x1c];
	cISC4View3DWin *view;                           // +0x1c
	char pad_0x20[0x24];
	cQueryTip_004C5BA0 *tip;                                 // +0x44
};
#pragma code_seg(".text$004C5BA0")
void cSC4ViewInputControlQuery_004C5BA0::UpdateTip(cQueryObject_004C5BA0 *first, cQueryObject_004C5BA0 *second)
{
	if ((first && first->GetTextCount()) || (second && second->GetTextCount()))
	{
		tip->SetFirstObject(first);
		tip->SetSecondObject(second);
		if (!tip->GetWindow()->IsVisible())
		{
			int x, y;
			RZGetWinMgr()->GetCursorRelativePosition(view->AsIGZWin(), x, y);
			tip->SetPosition(x, y);
			tip->GetWindow()->ShowWindow();
		}
	}
	else
	{
		view->ClearCursorText(0x2a456cb1);
		tip->GetWindow()->HideWindow();
	}
}
#pragma code_seg()
