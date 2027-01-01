#include "cGZPersistResourceKey.h"
#include "cISC4City.h"
#include "cISC4CitySituationManager.h"
#include "cSC4View3DWin.h"

extern cISC4City *g_b43cec_007ECF60;
bool CreateWindowFromResource_007ECF60(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t clsid, uint32_t iid, void **window);   // 0x005F9480
bool SetWindowVisible_007ECF60(cIGZWin *window, uint32_t id, bool visible, bool);         // 0x009AFCFE
bool SetWindowNotificationTargetRecursive_007ECF60(cIGZWin *window, cIGZWin *target);     // 0x009AFE1C

#pragma code_seg(".text$007ECF60")
void cSC4View3DWin::ShowMissionStatusPanel(uint32_t panelID)
{
	if (!missionStatusPanel && panelID)
	{
		cGZPersistResourceKey key(0, 0x96a006b0, panelID);
		CreateWindowFromResource_007ECF60(key, this, 0x10000006, 0x22ba0121, missionStatusPanel.AsPPVoid());
		if (missionStatusPanel)
		{
			SetWindowVisible_007ECF60(missionStatusPanel, 0xcc1a6983, false, false);
			missionStatusPanel->GZWinMoveTo(AsIGZWin()->GetW() - missionStatusPanel->GetW() - 8, 8);
			SetWindowNotificationTargetRecursive_007ECF60(missionStatusPanel, missionStatusPanel);
			missionStatusPanel->AddMessageFilter(this);
			cRZAutoRefCount<cIGZWin> background(missionStatusPanel->GetChildWindowFromID(0x10000005));
			cRZAutoRefCount<cIGZWin> text(background->GetChildWindowFromID(0xc3cb614));
			background->SetH(text->GetT() + 8);
			text->HideWindow();
			KillKeyboardScrolling();
			UpdateMissionStatusPanel();
			cISC4CitySituationManager *simulator = g_b43cec_007ECF60->GetCitySituationManager();
			if (simulator && !simulator->GetActiveSituation())
				UpdateMissionProgress(0, 1);
		}
	}
}
#pragma code_seg()
