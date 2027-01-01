#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZWinBtn.h"
#include "cISC424HourClock.h"
#include "cRZString.h"
#include "cSC4View3DWin.h"

extern cISC424HourClock *g24HourClock_00B43DBC;   // 0x00B43DBC
cIGZLanguageManager *RZGetLanguageManager();   // 0x00913D7A
namespace nsGZWinUtils { bool SetWindowCaption(cIGZWin *window, uint32_t id, const cIGZString &text); }   // 0x009AFD9D
namespace nsGZWinUtils { bool SetWindowVisible(cIGZWin *window, uint32_t id, bool visible, bool invalidate); }   // 0x009AFCFE

// Shows the time of day beside the cursor while it is over the clock.
#pragma code_seg(".text$007EA810")
void cSC4View3DWin::Update24HourClockHover()
{
	cISC424HourClock *clock = g24HourClock_00B43DBC;
	cIGZLanguageUtility *language = RZGetLanguageManager()->GetLanguageUtility(0);
	cIGZWinBtn *clockButton;
	cRZString text;
	language->MakeTimeString(clock->GetHour(), -1, -1, text);
	clockButton = 0;
	if (mainWindow->GetChildAsRecursive(0xaa75ca06, 0x8810, reinterpret_cast<void **>(&clockButton)))
	{
		if (clockButton->GetBtnFlag(0x2000))
		{
			cIGZWin *hover = mainWindow->GetChildWindowFromIDRecursive(0xaa771fd7);
			hover->SetFlag(0x800, true);
			hover->PullToFront();
			hover->SetFlag(0x800, false);
			hover->SetFlag(1, true);
			nsGZWinUtils::SetWindowCaption(mainWindow, 0xaa771fc7, text);
		}
		else
		{
			nsGZWinUtils::SetWindowVisible(mainWindow, 0xaa771fd7, false, false);
		}
	}
	if (clockButton)
		clockButton->Release();
}
#pragma code_seg()
