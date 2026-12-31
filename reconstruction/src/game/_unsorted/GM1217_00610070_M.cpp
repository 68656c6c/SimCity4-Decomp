void RZSTLFree(void *block);
struct B610_479 { char d[0x10]; ~B610_479(); };
struct P610 {
    void *p;
    __forceinline ~P610() { if (p != 0) { RZSTLFree(p); } }
};
struct S610_14 {
    P610 buf;
    virtual ~S610_14() {}
};
struct C610070 {
    B610_479 base4;
    S610_14 m14;
    char pad_0x1c[0x34 - 0x1c];
    P610 m34;
    char pad_0x38[0x48 - 0x38];
    P610 m48;
    virtual ~C610070() {}
    C610070 *Destroy(unsigned char f);
};
#pragma code_seg(".text$00610070")
C610070 *C610070::Destroy(unsigned char f)
{
    this->C610070::~C610070();
    if (f & 1)
    {
        operator delete(this);
    }
    return this;
}
#pragma code_seg()



