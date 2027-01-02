#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053E550")
uint32_t cSC4PathInfo::GetStopPointCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const
{
    uint32_t count = 0;
    unsigned wildcards = 0;
    if (pathType == 0)
    {
        wildcards = 0xf000000;
    }
    if (entryEdge == 0xff)
    {
        wildcards |= 0xff00;
    }
    if (0xff == exitEdge)
    {
        wildcards |= 0xff;
    }
    if (lane == 0xff)
    {
        wildcards |= 0xff0000;
    }
    unsigned key = ((((pathType | 0x10) << 8 | lane) << 8 | entryEdge) << 8) | exitEdge;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        unsigned stop = (*it).first;
        unsigned stopWildcards = 0;
        if ((uint8_t)(stop >> 8) == 0xff)
        {
            stopWildcards = 0xff00;
        }
        if ((uint8_t)stop == 0xff)
        {
            stopWildcards |= 0xff;
        }
        if ((stopWildcards | stop | wildcards) == (stopWildcards | key | wildcards))
        {
            count++;
        }
    }
    return count;
}
#pragma code_seg()

