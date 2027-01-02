// flags: o1
// cGZWinOptGrp: creates the caption, a text control.
#include "cGZWinOptGrp.h"
#include "cIGZWinText.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZWinCtrlMgr, 0x22C2EB1F, 0xC2C2EB0F> cWinCtrlMgrPtr;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C7D0A")
bool cGZWinOptGrp::create_main_caption()
{
	if (ChildExists(kCaptionID))
	{
		return true;
	}
	if (!check_label_font())
	{
		return false;
	}
	bool result = false;
	cWinCtrlMgrPtr ctrlMgr;
	if (!ctrlMgr)
	{
		return result;
	}
	cIGZWinText *child = 0;
	result = false;
	if (ctrlMgr->CreateCtrl(0x48963E33, 0x212CDC1F, reinterpret_cast<void **>(&child)))
	{
		child->AsIGZWin()->SetID(kCaptionID);
		child->SetCaption(*GetCaption());
		child->SetFont(labelFont);
		child->SetWinTextFlag(2, false);
		child->SetBackgroundOpaque(false);
		child->FitWindowToText(false, false);
		result = ChildAdd(child->AsIGZWin());
		child->Release();
		child = 0;
	}
	update_font_flags_label();
	update_label_color();
	return result;
}
#pragma code_seg()
