#include <string>
#include "cRZString.h"
struct X_006AC460_006AC460 { int v; };
struct G_006AC460_006AC460 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void vfn_0x90(); virtual void vfn_0x94();
    virtual X_006AC460_006AC460 *V38(int); };
extern G_006AC460_006AC460 *DAT_00b43d68_006AC460;
struct T_006AC460_006AC460 { char buf[sizeof(cRZString)]; char buf0[12]; cRZString *Make(int, int, int); };
struct Sub_006AC460_006AC460 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void vfn_0x30();
    virtual void V13(X_006AC460_006AC460 *); };
struct W_006AC460_006AC460 {
    char unknown_0x00[0xc];
    Sub_006AC460_006AC460 sub;
    std::string f10;
    int rc;
    int v;
    int o;
    void F(int o_, int v_);
};
#pragma code_seg(".text$006AC460")
void W_006AC460_006AC460::F(int o_, int v_)
{
    o = o_;
    v = v_;
    if (o_) {
        T_006AC460_006AC460 s;
        cRZString *r = s.Make(o_, v_, 1);
        std::string *p = r;
        if (p != &f10) f10 = *p;
        ((cRZString*)s.buf)->cRZString::~cRZString();
    } else {
        Sub_006AC460_006AC460 *sb = &sub;
        sb->V13(DAT_00b43d68_006AC460->V38(v_));
    }
}
#pragma code_seg()
