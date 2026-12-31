// near misses of w22_advice.cpp: Clone_004082F0 (0x407C50, register allocation of the zero constant), Read (0x4082F0, loop registers), constructor (0x4085D0, interleaving of the inlined cRZString member constructors)
// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cSLString.h"
#include "cSC4Advice.h"

void __cdecl ReadSubject_004082F0(cIGZIStream *in, uint32_t iid, void *outPtr, int flags); // 0x005D9730
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
template <class T> inline T *W_addr_004082F0(T &r) { return &r; }
#pragma code_seg(".text$004082F0")
bool cSC4Advice::Read(cIGZIStream &in)
{
    uint16_t version;
    version = version;
    in.GetUint16(version);
    in.GetSint32(m88);
    in.GetSint32(mGUID);
    in.GetSint32(mFlags);
    in.GetSint32(mAdvisorID);
    in.GetSint32(mPriority);
    in.GetSint32(mFrequency);
    in.GetSint32(mTimeOut);
    in.GetSint32(mMood);
    if (version > 3)
    {
        int32_t count;
        in.GetSint32(count);
        while (count)
        {
            int32_t item;
            --count;
            in.GetSint32(item);
            int32_t c_10 = item;
            mEffects.push_back(c_10);
        }
    }
    if (mSubject.p != 0)
    {
        cISC4AdviceSubject *old = mSubject.p;
        *W_addr_004082F0(mSubject.p) = 0;
        old->Release();
    }
    ReadSubject_004082F0(&in, 0x6A26D050, &mSubject.p, 0);
    SetFlags(0x10, true);
    return mA4 = !in.GetError();
}
#pragma code_seg()
