// flags: o1
// The message box; class and members in cGZWinMsgBox.h.
#include "gzcom.h"
#include "cGZWinMsgBox.h"
#include "cGZWinText.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009CE00B")
bool cGZWinMsgBox::Init()
{
	if (IsInitialized())
		return true;
	int32_t width;
	uint32_t s;
	int32_t base;
	cIGZWinCtrlMgr *svc;
	cIGZWin *titleWin;
	cIGZWin *msgWin;
	s = style & 0xFFFF;
	width = 200;
	int32_t titleW = 0;
	titleWin = 0;
	svc = RZGetWinCtrlMgr();
	switch (s)
	{
	case 0:
		width = 100;
		break;
	case 1:
	case 2:
	case 3:
		width = 0xD0;
		break;
	case 4:
	case 5:
		width = 0x13C;
		break;
	}
	base = width;
	if (width < 200)
		width = 200;
	if (GetCaption()->Strlen() > 0)
	{
		cRZString cap(*GetCaption());
		if (svc)
			titleText = svc->CreateLabel(0, cap);
		if (!titleText)
		{
			titleText = new cGZWinText;
			titleText->SetCaption(cap);
			titleText->AddRef();
		}
		titleWin = titleText->AsIGZWin();
		titleText->SetBackgroundOpaque(true);
		titleWin->SetFillColor(titleFill);
		titleText->SetWinTextFlag(1, true);
		if (!ChildAdd(titleWin))
		{
			GetWindowManager()->DestroyWindow(titleWin);
			return false;
		}
		titleText->FitWindowToText(false, false);
		titleW = titleWin->GetW() + 0x10;
	}
	if (width < titleW)
		width = titleW;
	if (svc)
		messageText = svc->CreateLabel(0, text);
	if (!messageText)
	{
		messageText = new cGZWinText;
		messageText->SetCaption(text);
		messageText->AddRef();
	}
	msgWin = messageText->AsIGZWin();
	messageText->SetAlignment(4);
	messageText->SetWinTextFlag(2, true);
	messageText->SetWinTextFlag(4, false);
	if (!ChildAdd(msgWin))
	{
		GetWindowManager()->DestroyWindow(msgWin);
		return false;
	}
	for (;;)
	{
		msgWin->SetW(width);
		messageText->FitWindowToText(false, false);
		if (msgWin->GetH() * 2 < width)
			break;
		width += 0x10;
	}
	int32_t y;
	if (GetCaption()->Strlen() > 0)
		y = msgWin->GetH() + titleWin->GetH() + 0x18;
	else
		y = msgWin->GetH() + 0x18;
	int32_t x = (width - base) / 2 + 8;
	cIGZWinBtn *btn;
	cIGZWin *w;
	switch (s)
	{
	case 0:
		btn = create_and_add_button(0x5301814A);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		cancelButton = btn;
		btn->AddRef();
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 1:
		btn = create_and_add_button(0x5301814A);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 2:
		btn = create_and_add_button(0x5301814B);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 3:
		btn = create_and_add_button(0x5301814C);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018149);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 4:
		btn = create_and_add_button(0x5301814C);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018149);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		x += w->GetW() + 8;
		btn->Release();
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 5:
		btn = create_and_add_button(0x53018146);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x5301814B);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		x += w->GetW() + 8;
		btn->Release();
		btn = create_and_add_button(0x53018148);
		if (!btn)
			return false;
		w = btn->AsIGZWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	default:
		return false;
	}
	SetArea(0, 0, width + 8, y + 8);
	if (GetCaption()->Strlen() > 0)
	{
		titleWin->SetW(GetW() - 0x10);
		titleWin->GZWinMoveTo(8, 8);
	}
	msgWin->SetW(GetW() - 0x10);
	if (GetCaption()->Strlen() > 0)
		msgWin->GZWinMoveTo(8, titleWin->GetB() + 8);
	else
		msgWin->GZWinMoveTo(8, 8);
	PrivateBuffer(true);
	cIGZWin *mainWin = GetMainWindow();
	if (!mainWin)
		return false;
	GZWinMoveTo((mainWin->GetW() - GetW()) / 2, (mainWin->GetH() - GetH()) / 2);
	SetFillColor(MakeFillColor(0x7C, 0x90, 0xFF));
	frameA = 0xFFFFFFFF;
	frameB = 0xFF808080;
	SetID(0xA999B756);
	return cGZWin::Init();
}

#pragma code_seg()
