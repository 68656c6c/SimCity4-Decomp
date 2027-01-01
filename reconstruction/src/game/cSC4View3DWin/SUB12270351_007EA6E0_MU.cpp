#include "cGZDate.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZWinText.h"
#include "cISC4Simulator.h"
#include "cRZDate.h"
#include "cRZString.h"
#include "cSC4View3DWin.h"

cIGZLanguageManager *RZGetLanguageManager_007EA6E0();   // 0x00913D7A
extern cISC4Simulator *DAT_00b43d5c_007EA6E0;

#pragma code_seg(".text$007EA6E0")
void cSC4View3DWin::UpdateSimulationClock()
{
	if (clockText && simulator)
	{
		cIGZLanguageUtility *language = RZGetLanguageManager_007EA6E0()->GetLanguageUtility(0);
		cIGZDate *simDate = simulator->GetSimDate();
		cRZString text;
		cGZDate start;
		DAT_00b43d5c_007EA6E0->GetSimStartDate(start);
		int years = simDate->Year() - start.Year();
		while (years > 10000)
			years -= 10000;
		language->MakeDateString(simDate->Month(), simDate->DayOfMonth(), years, text, 0);
		clockText->SetCaption(text);
	}
}
#pragma code_seg()
