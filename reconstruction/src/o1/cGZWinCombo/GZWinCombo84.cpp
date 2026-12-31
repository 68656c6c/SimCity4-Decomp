// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"
#include "cGZWinTextEdit.h"
#include "cIGZCOM.h"
#include "cIGZWinCtrlMgr.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$009CEE91")
bool cGZWinCombo::create_text_edit()
{
	if (get_text_edit())
		return true;
	cIGZWinCtrlMgr *svc = RZGetWinCtrlMgr();
	cIGZWinTextEdit *edit = 0;
	if (!GZCOM()->GetClassObject(0x231A1C58, 0x231A1C57, (void **)&edit))
	{
		edit = new cGZWinTextEdit(0x11FF);
		edit->AddRef();
	}
	cIGZWin *win = edit->AsIGZWin();
	win->SetID(0x53430D98);
	win->GZWinMoveTo(0, 0);
	win->SetFillColor(GetFillColor());
	edit->SetFlag(0x200);
	edit->SetFlag(1);
	edit->SetFlag(0x400);
	edit->SetFont(font);
	edit->SetTextGutterX(textGutterX);
	edit->SetTextGutterY(textGutterY);
	edit->SetOutlineUse(true, svc->DefaultColor(0xA8963FAD));
	bool r = ChildAdd(win);
	edit->Release();
	SetEditable(editable);
	return r;
}

#pragma code_seg()
