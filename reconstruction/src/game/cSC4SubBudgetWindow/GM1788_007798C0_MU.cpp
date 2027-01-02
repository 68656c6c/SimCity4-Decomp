#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinCombo.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinTextEdit.h"
#include "cSC4SubBudgetWindow.h"

cIGZCOM *GZCOM();   // 0x0090DDF1
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$007798C0")
void cSC4SubBudgetWindow::add_comboBox(cIGZWin *parent, uint32_t id, uint32_t x, uint32_t y, int32_t unused)
{
	cRZAutoRefCount<cIGZWin> child;
	cRZAutoRefCount<cIGZWinCombo> combo;
	if (GZCOM()->GetClassObject(0x59b, 0x412ce496, combo.AsPPVoid()))
	{
		combo->AsIGZWin()->SetID(id);
		combo->AsIGZWin()->SetArea(x, y, x + 0x78, y + 0xf);
		combo->SetFont(RZGetWinCtrlMgr()->SystemFont(0x4a809917));
		combo->SetFontColor(0, combo->AsIGZWin()->MakeFillColor(0x3f, 0x49, 0x67));
		combo->SetFontColor(2, combo->AsIGZWin()->MakeFillColor(0xff, 0xff, 0xff));
		combo->SetHighlightColor(combo->AsIGZWin()->MakeFillColor(0x11, 0x22, 0x66));
		{
			cIGZWin *window = combo->AsIGZWin();
			combo->AsIGZWin()->SetFillColor(window->MakeFillColor(0xde, 0xe8, 0xe3));
		}
		combo->SetDropDownOutlineColor(combo->AsIGZWin()->MakeFillColor(0, 0, 0));
		combo->AsIGZWin()->SetFlag(0x10000, true);
		combo->AsIGZWin()->SetFlag(0x800, false);
		combo->AsIGZWin()->SetFlag(4, true);
		combo->SetEditable(false);
		child = combo->AsIGZWin()->GetChildWindowFromIDRecursive(0x53430d98);
		cIGZWinTextEdit *edit = combo->GetTextEdit();
		if (edit)
		{
			edit->AddRef();
			edit->SetFillColor(edit->AsIGZWin()->MakeFillColor(0xde, 0xe8, 0xe3));
			edit->SetFontColor(0, edit->AsIGZWin()->MakeFillColor(0x3f, 0x49, 0x67));
			edit->Release();
		}
	}
	parent->ChildAdd(combo->AsIGZWin());
	combo = 0;
}
#pragma code_seg()
