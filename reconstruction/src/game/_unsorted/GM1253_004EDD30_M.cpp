extern char PTR_FUN_00a94068;
extern char PTR_FUN_00a94054;
void RZSTLFree(void *block);
struct gm1253_C_U { virtual void u0(); virtual void u1(); virtual void Release(); };
struct gm1253_C_RP { gm1253_C_U *p; ~gm1253_C_RP() { if (p) p->Release(); } };
struct __declspec(novtable) gm1253_C_I { virtual void s0(); };
struct gm1253_C_SB { void *p, *f, *e; ~gm1253_C_SB() { if (p) RZSTLFree(p); } };
struct gm1253_C_S : gm1253_C_I, gm1253_C_SB { int ref; virtual void s0(); ~gm1253_C_S() {} };
struct gm1253_C_D {
    void *vt0, *vt4;
    int m8;
    gm1253_C_S sc;
    char pad_0x20[0x24 - 0x20];
    gm1253_C_RP r24;
    ~gm1253_C_D() { vt0 = &PTR_FUN_00a94068; vt4 = &PTR_FUN_00a94054; }
    gm1253_C_D *DelDtor(unsigned char flags);
};
#pragma code_seg(".text$004EDD30")
gm1253_C_D *gm1253_C_D::DelDtor(unsigned char flags)
{
    this->gm1253_C_D::~gm1253_C_D();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}
#pragma code_seg()



