typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4WatercraftManager::Shutdown (mac 00385e6e, fp) */

struct R_005772B0 { virtual void q(); virtual void AddRef(); virtual void Release(); };
struct U_005772B0 { U_005772B0(); virtual void u0(); int rc; };
struct IA_005772B0 { virtual void a0(); };
struct IB_005772B0 { virtual void b0(); };
struct G_005772B0 : U_005772B0, IA_005772B0, IB_005772B0 {
    int f10, f14; bool f18; int f1c, f20, f24; R_005772B0 *f28;
    G_005772B0(R_005772B0 *r, int v);
    virtual void u0(); virtual void a0(); virtual void b0();
};
#pragma code_seg(".text$005772B0")
G_005772B0::G_005772B0(R_005772B0 *r, int v)
    : f10(0), f14(0), f18(false), f1c(v), f20(0), f24(0), f28(r)
{
    r->AddRef();
}
#pragma code_seg()




