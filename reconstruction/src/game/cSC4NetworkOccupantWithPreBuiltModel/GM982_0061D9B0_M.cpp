struct Strm {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char f14(void *v); virtual void vfn_0x18(); virtual char R16(unsigned short *v); virtual void vfn_0x20(); virtual char R32(unsigned *v);
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual char RF(float *v);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual bool Fail(); };
struct NO {
    char pad_u1[0x170]; float m170, m174, m178; char pad_0x17c[0x194 - 0x17c]; unsigned m194; float m198, m19c, m1a0, m1a4; unsigned m1a8; char m1ac[4];
    bool BRead(Strm *s); bool Read(Strm *s);
};
#pragma code_seg(".text$0061D9B0")
bool NO::Read(Strm *s)
{
    unsigned short ver;
    s->R16(&ver);
    if (ver < 3 || ver > 4) return false;
    if (BRead(s)) {
        s->RF(&m170);
        s->RF(&m174);
        s->RF(&m178);
        unsigned tmp;
        if (ver < 4) {
            s->R32(&tmp); s->R32(&tmp); s->R32(&tmp);
            s->R32(&tmp); s->R32(&tmp); s->R32(&tmp);
        }
        s->R32(&m1a8);
        s->f14(m1ac);
        s->R32(&m194);
        if (m194) {
            s->RF(&m198);
            s->RF(&m19c);
            s->RF(&m1a0);
            s->RF(&m1a4);
        }
        if (ver < 4) s->R32(&tmp);
    }
    return !s->Fail();
}
#pragma code_seg()


