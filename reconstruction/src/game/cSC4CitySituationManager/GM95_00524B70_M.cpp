#include "cSC4CitySituationManager.h"
#pragma code_seg(".text$00524B70")
bool cSC4CitySituationManager::GetSituationAura(float &radius, float &magnitude)
{
    bool r = 0;
    cISC4CitySituationAdvice *p = activeSituation;
    if (p) {
        int m = currentStatus;
        if (m == 2) p->GetFailureAura(radius, magnitude);
        else p->GetSuccessAura(radius, magnitude);
        r = 1;
    }
    return r;
}
#pragma code_seg()
