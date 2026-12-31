// flags: o1
// cGZWinOptGrp ("GZWinOptGrp" in the registry = class 0xA1336CC1, interface 0xA1336CC0): adds a button.
// image and imageArea may be 0, and nothing reads the third argument.
#include "cGZWinOptGrp.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZWinCtrlMgr, 0x22C2EB1F, 0xC2C2EB0F> cWinCtrlMgrPtr;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C82A2")
bool cGZWinOptGrp::OptBtnAdd(uint32_t id, const cIGZString &text, uint32_t style, cIGZBuffer *image, cRZRect *imageArea)
{
	if (!id)
		return false;
	if (GetChildWindowFromID(id))
		return false;
	if (!check_btn_font())
		return false;
	bool result;
	cWinCtrlMgrPtr ctrlMgr;
	if (!ctrlMgr)
		result = false;
	else
	{
		cIGZWinBtn *child = 0;
		ctrlMgr->CreateCtrl(0xA8963E4B, 0x8810, reinterpret_cast<void **>(&child));
		if (!child)
			result = false;
		else
		{
			if (image)
				child->SetStyle(4, image, imageArea);
			child->SetID(id);
			child->SetCaption(text);
			child->SetFont(buttonFont);
			child->SetBtnFlag(4, (flags >> 1) & 1);
			result = ChildAdd(child->AsIGZWin());
			update_button_colors();
			on_layout(GetW(), GetH());
			InvalidateSelfAndParents();
			if (child)
				child->Release();
		}
	}
	return result;
}


#pragma code_seg()
