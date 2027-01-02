#include <vector>
#include "gzcom.h"
struct E_577920_00577920 { cIGZUnknown *p; int a; int b; int c; int d; };
struct C_577920_00577920 {
    char unknown_0x00[0xc4];
    std::vector<E_577920_00577920> v;
    bool GetDisasterLocationByIndex(int i, cIGZUnknown **out, int *a, int *b);
};
#pragma code_seg(".text$00577920")
bool C_577920_00577920::GetDisasterLocationByIndex(int i, cIGZUnknown **out, int *a, int *b)
{
    if (i >= 0 && i < (int)v.size()) {
        E_577920_00577920 &e = v[i];
        cIGZUnknown *p = e.p;
        if (p) {
            *out = p;
            p->AddRef();
            if (a)
                *a = e.a;
            if (b)
                *b = e.b;
            return true;
        }
    }
    return false;
}
#pragma code_seg()
