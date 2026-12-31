#include "cSC4PathInfo.h"
#include "cRZRandom.h"

#pragma code_seg(".text$0053FA40")
const cISC4PathInfo::tPathPoints *cSC4PathInfo::GetRandomPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, float *length) const
{
    const tPath *result = 0;
    std::vector<const tPath *> found;
    uint32_t count = 0;
    uint32_t wanted = (((pathType << 16) | entryEdge) << 8) | exitEdge;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        if (((*it).first & 0xff00ffff) == wanted)
        {
            ++count;
            found.push_back(&(*it).second);
        }
    }
    if (count > 0)
    {
        result = found[random->RandomUint32Uniform(count)];
        if (length)
        {
            *length = result->length;
        }
    }
    return &result->points;
}
#pragma code_seg()
