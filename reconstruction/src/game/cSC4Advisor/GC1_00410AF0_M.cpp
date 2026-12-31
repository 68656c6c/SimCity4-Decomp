#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cISC4Advice.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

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
    in.GetSint32(mRow);
    in.GetGZStr(mName);
    in.GetGZStr(mPersonalName);
    in.GetSint32(mMonth);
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
        in.GetSint32(e.timeOutDay);
        in.GetSint32(e.lastMonth);
        in.GetSint32(e.nextDay);
        mAdvices.push_back(e);
        in.GetSint8(cur);
        if (cur)
        {
            mCurrentAdvices[e.advice] = index;
        }
        int32_t evt;
        in.GetSint32(evt);
        if (evt)
        {
            mEventAdvices.insert(std::pair<const int32_t, int32_t>(evt, index));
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
        mEvents.push_back(std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> >(first, subject));
    }
    return !in.GetError();
}
#pragma code_seg()
