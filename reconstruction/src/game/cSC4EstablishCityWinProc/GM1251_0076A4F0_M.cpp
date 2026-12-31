void RZSTLFree(void *block);
struct R_0076A4F0 { virtual void d0(); virtual void d1(); virtual void Release(); };
struct AR_0076A4F0 { R_0076A4F0 *p; ~AR_0076A4F0() { if (p) p->Release(); } };
struct V_0076A4F0 { void *b, *e, *c; ~V_0076A4F0() { if (b) RZSTLFree(b); } };
struct C_0076A4F0 {
    virtual void q0();
    int f4;
    V_0076A4F0 v8;
    char pad_0x14[0x1c - 0x14];
    AR_0076A4F0 r;
    ~C_0076A4F0() {}
    C_0076A4F0 *Dtor(unsigned char flags);
};
#pragma code_seg(".text$0076A4F0")
C_0076A4F0 *C_0076A4F0::Dtor(unsigned char flags)
{
    this->C_0076A4F0::~C_0076A4F0();
    if (flags & 1) operator delete(this);
    return this;
}
#pragma code_seg()




