#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

template <class T> struct ARef_00686150 {
    T* p;
    ARef_00686150() : p(0) {}
    ARef_00686150& operator=(const ARef_00686150& o)
    {
        if (&o != this)
        {
            T* q = o.p;
            T* old = p;
            if (q != old)
            {
                if (q) q->AddRef();
                p = q;
                if (old) old->Release();
            }
        }
        return *this;
    }
};
struct Rec686_00686150 {
    int a, b;
    cRZString name;
    ARef_00686150<cIGZUnknown> ref;
    Rec686_00686150(const Rec686_00686150& o);
};
#pragma code_seg(".text$00686150")
Rec686_00686150::Rec686_00686150(const Rec686_00686150& o)
{
    a = o.a;
    b = o.b;
    name = o.name;
    ref = o.ref;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
