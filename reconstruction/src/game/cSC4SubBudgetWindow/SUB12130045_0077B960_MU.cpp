#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinFlatRect.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"

cIGZCOM *GZCOM();   // 0x0090DDF1
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$0077B960")
void cSC4SubBudgetWindow::add_image_button2(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, uint32_t imageID, char unused, bool withCaption)
{
	cSLBuffer image(0, 0x46a006b0, imageID, 1, false);
	cRZString caption;
	cIGZBuffer *buffer = image.mBuffer;
	cIGZWinBtn *button;
	cIGZWin *window;
	if (buffer != 0)
	{
		button = RZGetWinCtrlMgr()->CreateButton(2, id, caption, buffer, buffer->GetBufferArea(), 0);
		window = button->AsIGZWin();
		window->SetArea(*buffer->GetBufferArea());
	}
	else
	{
		button = RZGetWinCtrlMgr()->CreateButton(2, id, caption, 0, 0, 0);
		button->AsIGZWin()->SetSize(0x1a, 0x10);
	}
	if (withCaption)
	{
		button->AsIGZWin()->SetFlag(0x10000, false);
		button->AsIGZWin()->SetFlag(0x20000, true);
		button->AsIGZWin()->SetFlag(0x40000, true);
		button->AsIGZWin()->SetFlag(0x800, false);
		button->SetFont(RZGetWinCtrlMgr()->SystemFont(0x4a809919));
	}
	window = button->AsIGZWin();
	button->SetBtnFlag(4, withCaption);
	button->SetSoundID(0, 0x4a5c31d7);
	button->SetFontColor(0, button->AsIGZWin()->MakeFillColor(0x3f, 0x49, 0x67));
	button->SetFontColor(2, button->AsIGZWin()->MakeFillColor(0x3f, 0x49, 0x67));
	button->SetFontColor(1, button->AsIGZWin()->MakeFillColor(0x66, 0x66, 0x66));
	button->AsIGZWin()->SetFlag(4, true);
	window->GZWinMoveTo(x, y);
	cIGZWinFlatRect *frame;
	if (GZCOM()->GetClassObject(0xc2afa76e, 0xc2afa76f, reinterpret_cast<void **>(&frame)))
	{
		cIGZWin *frameWindow = frame->AsIGZWin();
		frameWindow->SetArea(*window->GetArea());
		frameWindow->GZWinMoveTo(x, y);
		window->GZWinMoveTo(0, 0);
		frameWindow->SetFlag(0x10000, false);
		frameWindow->SetFlag(0x20000, false);
		frameWindow->SetFlag(0x40000, false);
		frameWindow->SetFlag(0x800, false);
		frameWindow->SetID(id + 0x100);
		frame->SetFillColor(0xff, 0, 0xff);
		frame->SetOutlineFlags(0x40);
		parent->ChildAdd(frameWindow);
		frameWindow->ChildAdd(window);
		frame->Release();
	}
	button->Release();
}
#pragma code_seg()
