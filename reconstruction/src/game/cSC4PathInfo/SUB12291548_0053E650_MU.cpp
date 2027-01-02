#include "cSC4PathInfo.h"

#pragma code_seg(".text$0053E650")
// Counts the stop points whose key matches; 0xff in a byte of either key is a wildcard for that byte.
uint32_t cSC4PathInfo::GetStopPointCount(uint32_t key) const
{
    uint32_t count = 0;
    uint32_t keyMask = 0;
    if ((uint8_t)(key >> 16) == 0xff)
        keyMask |= 0xff0000;
    uint32_t stopKey = (key & 0x0fffffff) | 0x10000000;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it) {
        uint32_t stop = (*it).first;
        uint32_t stopMask = 0;
        if ((uint8_t)(stop >> 8) == 0xff)
            stopMask = 0xff00;
        if ((uint8_t)stop == 0xff)
            stopMask |= 0xff;
        if ((stop | keyMask) == (stopKey | keyMask))
            ++count;   // (two arms instead of ||: found by trying)
        else if ((stop | stopMask) == (stopKey | stopMask))
            ++count;
    }
    return count;
}
#pragma code_seg()
