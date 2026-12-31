#include "cSC4PathInfo.h"
#include "cISC4NetworkOccupant.h"

#pragma code_seg(".text$0053EBB0")
void cSC4PathInfo::InitializeNetworkConnectionBitmap(cISC4NetworkOccupant *occupant)
{
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        if ((key & 0xf0000000) == 0)
            occupant->AddPathConnection((key >> 24) & 0xf, (uint8_t)(key >> 8), (uint8_t)key);
    }
}
#pragma code_seg()
