// flags: o1
// near misses of dec/f71_cheat.cpp: GetCheatCodeSaveData (frame/register allocation), DoesCheatCodeMatch_00921060 (local slot order),
// EnableCheatCodes_00921060 (slot of the empty helper object / n), Ctor_00921060 (lea scheduling)
// cGZCheatCodeManager (Mac name; vtable 0x00ACFCD0, secondary vtables at +4/+8).
// Small methods. Slot order follows gzcom-dll's cIGZCheatCodeManager.
#include <string>
#include "gzcom.h"

#include <list>
#include <string.h>
#include <vector>
#include <set>
#include <algorithm>
#include "cRZString.h"
#include "cGZCheatCodeManager.h"

inline const uint32_t &MinU_00921060(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }

#pragma code_seg(".text$00921060")
bool cGZCheatCodeManager::GetCheatCodeSaveData(void *buf, uint32_t *size)
{
    uint32_t pwLen = passwordLen;
    uint32_t padded = ((pwLen - 1) | 3) + 1;    // rounded up to a multiple of 4
    uint32_t histBytes = history.size() * sizeof(sRec);
    uint32_t stateBytes = states.size() * sizeof(uint32_t);
    *size = stateBytes + histBytes + padded + 0x14;
    if (buf)
    {
        uint32_t *p = (uint32_t *)buf;
        *p++ = *size;
        *p++ = padded;
        *p++ = pwLen;
        memset(p, 0, padded);
        if (password)
            memcpy(p, password, pwLen);
        uint32_t *q = (uint32_t *)((char *)p + padded);
        *q++ = histBytes;
        int n = history.size();
        for (int i = 0; i < n; i++)
        {
            *q++ = history[i].id;
            *q++ = history[i].b;
            *q++ = history[i].c;
            *q++ = history[i].d;
        }
        *q++ = stateBytes;
        std::set<uint32_t, sLessU>::iterator it = states.begin();
        int m = states.size();
        for (; m > 0; m--, ++it)
            *q++ = *it;
    }
    return true;
}


#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
