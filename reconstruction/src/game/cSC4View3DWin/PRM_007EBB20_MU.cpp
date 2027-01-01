#include "cISC4City.h"
#include "cISC4CitySituationAdvice.h"
#include "cISC4CitySituationManager.h"
#include "cSC4View3DWin.h"
#include "cSLString.h"

extern cISC4City *gCity_007EBB20;   // 0x00B43CEC
namespace nsGZWinUtils { bool SetWindowCaption(cIGZWin *window, uint32_t id, const cIGZString &text); }   // 0x009AFD9D

#pragma code_seg(".text$007EBB20")
void cSC4View3DWin::UpdateMissionProgress(cIGZUnknown *situation, uint32_t progress)
{
    if (missionStatusPanel)
    {
        cISC4CitySituationManager *situations = gCity_007EBB20->GetCitySituationManager();
        if (situations)
        {
            cISC4CitySituationAdvice *advice = situations->GetActiveSituation();
            cRZAutoRefCount<cIGZWin> frame(missionStatusPanel->GetChildWindowFromID(0x10000005));
            cRZAutoRefCount<cIGZWin> progressText(frame->GetChildWindowFromID(0xc3cb614));
            cRZString text;
            if (situation)
            {
                if (progress)
                {
                    cRZString condition;
                    if (advice->GetSuccessConditionText(condition))
                    {
                        nsGZWinUtils::SetWindowCaption(missionStatusPanel, 0x8c087e51, condition);
                        text = *advice->GetProgressText(situations->GetCurrentTargetIndex());
                        nsGZWinUtils::SetWindowCaption(missionStatusPanel, 0x6c3cb626, text);
                    }
                }
            }
            else
            {
                nsGZWinUtils::SetWindowCaption(missionStatusPanel, 0x8c087e51, cSLString(0x6a231ea4, 0xac2bd618, true));
            }
            if (!text.empty())
            {
                frame->SetH(progressText->GetB() + 8);
                progressText->ShowWindow();
            }
            else
            {
                frame->SetH(progressText->GetT() + 8);
                progressText->HideWindow();
            }
        }
    }
}
#pragma code_seg()
