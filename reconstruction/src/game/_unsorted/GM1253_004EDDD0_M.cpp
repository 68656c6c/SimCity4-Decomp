extern char PTR_FUN_00a940e4;
extern char PTR_FUN_00a940d0;
void RZSTLFree(void *block);
struct gm1253_E_U { virtual void u0(); virtual void u1(); virtual void Release(); };
struct gm1253_E_RP { gm1253_E_U *p; ~gm1253_E_RP() { if (p) p->Release(); } };
struct __declspec(novtable) gm1253_E_I { virtual void s0(); };
struct gm1253_E_SB { void *p, *f, *e; ~gm1253_E_SB() { if (p) RZSTLFree(p); } };
struct gm1253_E_S : gm1253_E_I, gm1253_E_SB { int ref; virtual void s0(); ~gm1253_E_S() {} };
struct gm1253_E_D {
    void *vt0, *vt4;
    int m8;
    gm1253_E_S sc;
    char pad_0x20[0x24 - 0x20];
    gm1253_E_RP r24;
    ~gm1253_E_D() { vt0 = &PTR_FUN_00a940e4; vt4 = &PTR_FUN_00a940d0; }
    gm1253_E_D *DelDtor(unsigned char flags);
};
#pragma code_seg(".text$004EDDD0")
gm1253_E_D *gm1253_E_D::DelDtor(unsigned char flags)
{
    this->gm1253_E_D::~gm1253_E_D();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}
#pragma code_seg()



