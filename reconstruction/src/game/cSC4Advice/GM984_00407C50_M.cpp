// near misses of w22_advice.cpp: Clone (0x407C50, register allocation of the zero constant), Read (0x4082F0, loop registers), constructor (0x4085D0, interleaving of the inlined cRZString member constructors)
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
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cSLString.h"
#include "cSC4Advice.h"

cIGZCOM *GZCOM();

// event subject (location/object) of an advice; only the used slots

// gAdviceCounter: 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


#pragma code_seg(".text$00407C50")
bool cSC4Advice::Clone(cISC4Advice **out)
{
    if (m88 && out)
    {
        *out = 0;
        cRZAutoRefCount<cISC4Advice> copy;
        cIGZCOM *com = GZCOM();
        void ** a_2 = copy.AsPPVoid();
        com->GetClassObject(static_cast<cIGZSerializable *>(this)->GetGZCLSID(), 0x8A09F5F5, a_2);
        if (copy)
        {
            if (copy->Init(m88))
            {
                copy->SetAdvisorID(GetAdvisorID());
                cISC4AdviceSubject *subject = GetEventSubject();
                cRZAutoRefCount<cIGZUnknown> clone;
                if (!subject || subject->Clone((cISC4AdviceSubject **)clone.AsPPVoid()))
                {
                    copy->SetEventSubject((cISC4AdviceSubject *)(cIGZUnknown *)clone);
                    *out = copy;
                    copy->AddRef();
                    return true;
                }
            }
        }
    }
    return false;
}
#pragma code_seg()





