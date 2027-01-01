#include <hash_map>
#include <vector>
#include <algorithm>
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"
typedef unsigned char uchar;
extern float kZeroF_b228c4_00541670;
extern unsigned long kNetworkMask_a99ce0_00541670[13];
extern uchar kEntryMask_a99f1c_00541670[4];
extern uchar kExitMask_a99f18_00541670[4];
struct PtVec_00541670 : std::vector<cS3DVector3> {
    void resize(unsigned n, const cS3DVector3 &x);
};
struct PathEntry_00541670 { PtVec_00541670 points; float length; uchar flags; };
typedef std::hash_map<unsigned long, PathEntry_00541670> PathMap_00541670;
typedef std::hash_multimap<unsigned long, PathEntry_00541670> PathMultiMap_00541670;
struct cSC4PathInfo_00541670 {
    void *vt;
    char pad_0x04[0x18];
    PathMap_00541670 paths;
    void RemoveWrongWayPaths(cISC4NetworkOccupant *occupant);
    unsigned long GetUnusedKey_00541670(int type, uchar from, uchar to, unsigned int lane); // 0053DDE0
};
#pragma code_seg(".text$00541670")
void cSC4PathInfo_00541670::RemoveWrongWayPaths(cISC4NetworkOccupant *occupant)
{
    PathMap_00541670::iterator it = paths.begin();
    uchar oneWay = occupant->GetOneWayDirections();
    PathMultiMap_00541670 reversed(100);
    unsigned long allowed = static_cast<uint8_t>(occupant->GetActiveEdgesForType(10));   // both results are read as one byte (0x005416C8, 0x005416F8)
    unsigned long connected = 0;
    for (int i = 0; i < 13; i++)
    {
        if (kNetworkMask_a99ce0_00541670[i] & 0xc49)
            connected |= static_cast<uint8_t>(occupant->GetActiveEdgesForTypeNoGroup(i));
    }
    while (it != paths.end())
    {
        unsigned long key = (*it).first;
        unsigned long type = (key >> 24) & 0xf;
        uchar lane = (uchar)(key >> 16);
        unsigned long variant = key >> 28;
        uchar from = (uchar)(key >> 8);
        uchar to = (uchar)key;
        if (type != 1)
        {
            ++it;
            continue;
        }
        if ((from < 4 && !(connected & (1 << from))) || (to < 4 && !(connected & (1 << to))))
        {
            ++it;
            continue;
        }
        if (!((from < 4 && (kEntryMask_a99f1c_00541670[from] & oneWay)) || (to < 4 && (kExitMask_a99f18_00541670[to] & oneWay))))
        {
            ++it;
            continue;
        }
        if (variant == 0
            && !(to < 4 && (kEntryMask_a99f1c_00541670[to] & oneWay))
            && !(from < 4 && ((kExitMask_a99f18_00541670[from] & oneWay) || !(allowed & (1 << from))))
            && !(to < 4 && !(allowed & (1 << to))))
        {
            const PathEntry_00541670 &src = (*it).second;
            PathEntry_00541670 &dst = (*reversed.insert(PathMultiMap_00541670::value_type((((unsigned long)lane | 0x100) << 8 | to) << 8 | from, PathEntry_00541670()))).second;
            dst.flags = src.flags;
            dst.length = src.length;
            unsigned int count = src.points.size();
            dst.points.resize(count, cS3DVector3(kZeroF_b228c4_00541670, kZeroF_b228c4_00541670, kZeroF_b228c4_00541670));
            std::copy(src.points.rbegin(), src.points.rend(), dst.points.begin());
        }
        paths.erase(it++);
    }
    for (PathMultiMap_00541670::iterator j = reversed.begin(); j != reversed.end(); ++j)
    {
        unsigned long oldKey = (*j).first;
        unsigned long newKey = GetUnusedKey_00541670((oldKey >> 24) & 0xf, (uchar)(oldKey >> 8), (uchar)oldKey, (uchar)(oldKey >> 16));
        paths[newKey] = (*j).second;
    }
}
#pragma code_seg()
// @place 0053D600 ??$__copy@V?$reverse_iterator@PBUcS3DVector3@@@_STL@@PAUcS3DVector3@@H@_STL@@YAPAUcS3DVector3@@V?$reverse_iterator@PBUcS3DVector3@@@0@0PAU1@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00584660 ?clear@?$hashtable@U?$pair@$$CBKUPathEntry_00541670@@@_STL@@KU?$hash@K@2@U?$_Select1st@U?$pair@$$CBKUPathEntry_00541670@@@_STL@@@2@U?$equal_to@K@2@V?$allocator@U?$pair@$$CBKUPathEntry_00541670@@@_STL@@@2@@_STL@@QAEXXZ
