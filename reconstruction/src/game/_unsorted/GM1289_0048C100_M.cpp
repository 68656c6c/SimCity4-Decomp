#include "gzcom.h"
#include "SC4MessageIDs.h"
typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


struct cIFilter2_gm1289h { virtual void f0() = 0; };
struct cSC4OccupantFilter_gm1289h : cIGZUnknown, cIFilter2_gm1289h {
    cSC4OccupantFilter_gm1289h();
    int rc;
};
struct Filt_gm1289h : cSC4OccupantFilter_gm1289h {
    int c;
    int d;
    Filt_gm1289h() : c(0), d(0) {}
    bool QueryInterface(uint, void **); uint AddRef(); uint Release(); void f0();
};
struct cIReg_gm1289h { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void Reg(void *p, uint id); };
extern cIReg_gm1289h *g_b43ccc_gm1289h;
struct Host_gm1289h {
    int m0, m4;
    int m8;
    bool inited;
    Filt_gm1289h *filter;
    bool Init();
};
#pragma code_seg(".text$0048C100")
bool Host_gm1289h::Init()
{
    if (!inited) {
        if (g_b43ccc_gm1289h)
            g_b43ccc_gm1289h->Reg(&m8, kSC4MessagePostCityInitComplete);
        filter = new Filt_gm1289h;
        filter->AddRef();
        inited = true;
    }
    return true;
}
#pragma code_seg()











