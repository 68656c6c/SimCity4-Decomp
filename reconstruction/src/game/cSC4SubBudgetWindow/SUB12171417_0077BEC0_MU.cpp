#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$0077BEC0")
void cSC4SubBudgetWindow::SetEmptyWindow(cIGZWin *window, const cRZString &title, const cRZString &text)
{
	cRZAutoRefCount<cIGZWinGen> general;
	if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, general.AsPPVoid()))
	{
		mInfoWindow = general->AsIGZWin();
		general->SetWinGenFlag(1, false);
		general->SetWinGenFlag(2, false);
		general->SetWinGenFlag(0x10000, false);
		general->SetWinGenFlag(0x20, false);
		general->SetWinGenFlag(0x40, false);
		general->SetWinGenFlag(0x1000, true);
		general->SetWinGenFlag(0x2000, true);
		general->SetWinGenFlag(0x4000, true);
		mInfoWindow->SetFlag(0x10000, false);
		mInfoWindow->SetFlag(0x200000, false);
		mInfoWindow->SetFlag(0x800, true);
		mInfoWindow->PullToFront();
		mInfoWindow->SetFlag(0x800, false);
		mInfoWindow->SetID(0x423278d);
		window->ChildAdd(mInfoWindow);

		cRZAutoRefCount<cIGZWinGen> textGeneral;
		if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, textGeneral.AsPPVoid()))
		{
			mInfoTextWindow = textGeneral->AsIGZWin();
			textGeneral->SetWinGenFlag(1, false);
			textGeneral->SetWinGenFlag(2, false);
			textGeneral->SetWinGenFlag(0x10000, false);
			textGeneral->SetWinGenFlag(0x20, false);
			textGeneral->SetWinGenFlag(0x40, false);
			textGeneral->SetWinGenFlag(0x1000, true);
			textGeneral->SetWinGenFlag(0x2000, false);
			textGeneral->SetWinGenFlag(0x4000, true);
			mInfoTextWindow->SetFlag(0x100, true);
			mInfoTextWindow->SetFlag(0x10000, true);
			mInfoTextWindow->SetFlag(0x20000, true);
			mInfoTextWindow->SetFlag(0x200000, true);
			mInfoTextWindow->SetFlag(0x800, false);
			mInfoTextWindow->SetFlag(4, true);
			mInfoTextWindow->SetID(0x423278f);
			mInfoWindow->ChildAdd(mInfoTextWindow);
		}
		cSLBuffer image(0x856ddbac, 0x46a006b0, 0x144161e4, 1, false);
		textGeneral->SetBackgroundBitmap(2, image.mBuffer.p);
		mInfoWindow->SetSize(300, 100);
		mInfoTextWindow->SetSize(300, 100);
		mInfoWindow->GZWinMoveTo(0, 0);
		mInfoTextWindow->GZWinMoveTo(0, 0);
		window->SetSize(300, 100);
		window->GZWinMoveTo((window->GetParentWin()->GetW() - window->GetW()) / 2, (window->GetParentWin()->GetH() - window->GetH()) / 2);
		add_text(mInfoTextWindow, 0xabce000, 10, 5, title, 0, 0xea85d307, 0x44, 0x55, 0x66);
		add_text(mInfoTextWindow, 0xabce001, 0xf, 0x19, text, 99, 0xea85d308, 0x44, 0x55, 0x66);
		add_image_button2(mInfoWindow, 0x385, 0, 0, 0x14416242, 0, false);
		add_image_button2(mInfoWindow, 0xcc, 0x10d, 0xb, 0x140155b4, 0, false);
		mInfoWindow->GetChildWindowFromIDRecursive(0x385)->SetSize(300, 100);
		mInfoWindow->GetChildWindowFromIDRecursive(0x485)->SetSize(300, 100);
		mInfoWindow->GetChildWindowFromIDRecursive(0x385)->SetNotificationTarget(window);
		mInfoWindow->GetChildWindowFromIDRecursive(0xcc)->SetNotificationTarget(window);
	}
}
#pragma code_seg()
