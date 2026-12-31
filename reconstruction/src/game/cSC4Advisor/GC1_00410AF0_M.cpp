// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cSLString.h"
#include "cSC4Advisor.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cGZMessage;

// the entries of the current-advice list (16 bytes)

void __cdecl ReadObjectRef(cIGZIStream *in, uint32_t iid, void *outPtr, int flags);   // 0x005D9730
// Table reader (no Mac name; names inferred): +0 Lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString holding the last string read.

#pragma code_seg(".text$00410AF0")
bool cSC4Advisor::Read(cIGZIStream &in)
{
    uint16_t version;
    int8_t cur;
    in.GetUint16(version);
    if (version != 3)
    {
        return false;
    }
    in.GetSint32(m14);
    in.GetGZStr(mName);
    in.GetGZStr(mPersonalName);
    in.GetSint32(m58);
    in.GetSint32(mDay);
    in.GetSint32(mID);
    in.GetSint32(mCursor);
    cAdviceInfo e;
    int32_t n;
    in.GetSint32(n);
    while (n--)
    {
        int32_t index = (int32_t)mAdvices.size();
        ReadObjectRef(&in, 0x8A09F5F5, e.advice.AsPPVoid(), 0);
        in.GetSint32(e.f8);
        in.GetSint32(e.fc);
        in.GetSint32(e.f4);
        mAdvices.push_back(e);
        in.GetSint8(cur);
        if (cur)
        {
            mPending[e.advice] = index;
        }
        int32_t evt;
        in.GetSint32(evt);
        if (evt)
        {
            m6c.insert(std::pair<const int32_t, int32_t>(evt, index));
        }
    }
    int32_t n2;
    in.GetSint32(n2);
    while (n2--)
    {
        int32_t first;
        in.GetSint32(first);
        cRZAutoRefCount<cIGZUnknown> subject;
        ReadObjectRef(&in, 0x6A26D050, subject.AsPPVoid(), 0);
        mB0.push_back(std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> >(first, subject));
    }
    return !in.GetError();
}
#pragma code_seg()
