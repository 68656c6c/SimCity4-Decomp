#include "cSC4PathInfo.h"
#include "cRZRandom.h"

#pragma code_seg(".text$0053FB80")
const cISC4PathInfo::tPathPoints *cSC4PathInfo::GetRandomPathWildcard(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, uint32_t *pathKey, float *length) const
{
    const tPath *result = 0;
    std::vector<const tPath *> found;
    std::vector<uint32_t> keys;
    uint32_t count = 0;
    uint32_t mask = 0xff00ffff;
    if (pathType == 0)
        mask = 0xf000ffff;
    if (entryEdge == 0xff)
        mask &= 0xffff00ff;
    if (exitEdge == 0xff)
        mask &= 0xffffff00;
    uint32_t wanted = (((uint32_t)pathType << 16 | entryEdge) << 8 | exitEdge) & mask;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it) {
        if (((*it).first & mask) == wanted) {
            ++count;
            found.push_back(&(*it).second);
            if (pathKey)
                keys.push_back((*it).first);
        }
    }
    if (count > 0) {
        uint32_t index = random->RandomUint32Uniform(count);
        result = found[index];
        if (length)
            *length = result->length;
        if (pathKey)
            *pathKey = keys[index];
    }
    return &result->points;
}
#pragma code_seg()
