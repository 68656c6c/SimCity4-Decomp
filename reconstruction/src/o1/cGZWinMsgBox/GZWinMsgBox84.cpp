// flags: o1
// The message box; class and members in cGZWinMsgBox.h.
#include "gzcom.h"
#include "cGZWinMsgBox.h"
#include "cGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009CDCA2")
cIGZWinBtn *cGZWinMsgBox::create_and_add_button(uint32_t id)
{
	uint32_t red = MakeFillColor(0xC0, 0, 0);
	uint32_t green = MakeFillColor(0, 0xC0, 0);
	uint32_t yellow = MakeFillColor(0xC0, 0xC0, 0);
	cIGZWinCtrlMgr *svc = RZGetWinCtrlMgr();
	cIGZString *cap;
	if (svc)
		cap = svc->DefaultText(id);
	else
		cap = 0;
	cRZString str;
	cIGZWinBtn *btn;
	if (!svc || !(btn = svc->CreateButton(id, str, 0, 0, 0)))
	{
		btn = new cGZWinBtn;
		btn->AddRef();
		btn->SetStyle(2, 0, 0);
		btn->AsIGZWin()->SetID(id);
	}
	cIGZWin *win = btn->AsIGZWin();
	switch (id)
	{
	case 0x53018146:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Abort"));
		win->SetFillColor(red);
		break;
	case 0x53018147:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Cancel"));
		win->SetFillColor(red);
		break;
	case 0x53018148:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Ignore"));
		win->SetFillColor(yellow);
		break;
	case 0x53018149:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("No"));
		win->SetFillColor(red);
		break;
	case 0x5301814A:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("OK"));
		win->SetFillColor(green);
		break;
	case 0x5301814B:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Retry"));
		win->SetFillColor(green);
		break;
	case 0x5301814C:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Yes"));
		win->SetFillColor(green);
		break;
	default:
		GetWindowManager()->DestroyWindow(win);
		btn->Release();
		return 0;
	}
	btn->FitSizeToContent();
	btn->SetBtnFlag(0x20, false);
	win->SetW(100);
	if (!ChildAdd(win))
	{
		GetWindowManager()->DestroyWindow(win);
		btn->Release();
		return 0;
	}
	return btn;
}

#pragma code_seg()
