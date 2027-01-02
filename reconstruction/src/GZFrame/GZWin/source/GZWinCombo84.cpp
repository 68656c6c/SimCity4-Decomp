// flags: o1
// cGZWinCombo: creates the text field that shows the selection.
#include "cGZWinCombo.h"
#include "cGZWinTextEdit.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZCOM.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$009CEE91")
bool cGZWinCombo::create_text_edit()
{
	if (get_text_edit())
		return true;
	cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
	cIGZWinTextEdit *edit = 0;
	if (!GZCOM()->GetClassObject(0x231A1C58, 0x231A1C57, reinterpret_cast<void **>(&edit)))
	{
		edit = new cGZWinTextEdit(0x11FF);
		edit->AddRef();
	}
	cIGZWin *win = edit->AsIGZWin();
	win->SetID(kTextEditID);
	win->GZWinMoveTo(0, 0);
	win->SetFillColor(GetFillColor());
	edit->SetFlag(cGZWinTextEdit::kFlagSingleLine);
	edit->SetFlag(cGZWinTextEdit::kFlagEditable);
	edit->SetFlag(cGZWinTextEdit::kFlagNotifyOnReturn);
	edit->SetFont(font);
	edit->SetTextGutterX(textGutterX);
	edit->SetTextGutterY(textGutterY);
	edit->SetOutlineUse(true, ctrlMgr->DefaultColor(0xA8963FAD));
	bool added = ChildAdd(win);
	edit->Release();
	SetEditable(editable);
	return added;
}

#pragma code_seg()
