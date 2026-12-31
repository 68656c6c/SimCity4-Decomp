struct St5e_005E10B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool ReadF(float* p);
    virtual bool ReadU8(unsigned char* p);
    virtual void vfn_0x18(); virtual bool ReadU16(unsigned short* p);
    virtual void vfn_0x20(); virtual bool ReadU32(unsigned* p);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool Fail();
};
struct E5e_005E10B0 { unsigned a; unsigned char b[10]; char unknown_0x0e[2]; };
struct V5e_005E10B0 { E5e_005E10B0* b; E5e_005E10B0* e; E5e_005E10B0* c; void Resize(unsigned n); };   // 0x5E1020
struct R5e_005E10B0 { int a, b, c; };
void ReadRect_5da550_005E10B0(St5e_005E10B0* s, R5e_005E10B0* r);   // 0x5DA550 cdecl
struct C5e_005E10B0 {
    char unknown_0x00[0x30]; R5e_005E10B0 f30; R5e_005E10B0 f3c; float f48; V5e_005E10B0 v4c;
    bool ReadBase_005E10B0(St5e_005E10B0* s);   // 0x5E8D60
    bool Read(St5e_005E10B0* s);
};
#pragma code_seg(".text$005E10B0")
bool C5e_005E10B0::Read(St5e_005E10B0* s)
{
    unsigned short ver;
    s->ReadU16(&ver);
    if (ver != 2)
        return false;
    if (ReadBase_005E10B0(s))
    {
        ReadRect_5da550_005E10B0(s, &f30);
        ReadRect_5da550_005E10B0(s, &f3c);
        s->ReadF(&f48);
        unsigned n;
        s->ReadU32(&n);
        V5e_005E10B0* v = &v4c;
        v->Resize(n);
        int cnt = v->e - v->b;
        for (int i = 0; i < cnt; i++)
        {
            E5e_005E10B0& e = v->b[i];
            s->ReadU32(&e.a);
            s->ReadU8(&e.b[0]);
            s->ReadU8(&e.b[1]);
            s->ReadU8(&e.b[2]);
            s->ReadU8(&e.b[3]);
            s->ReadU8(&e.b[4]);
            s->ReadU8(&e.b[5]);
            s->ReadU8(&e.b[6]);
            s->ReadU8(&e.b[7]);
            s->ReadU8(&e.b[8]);
            s->ReadU8(&e.b[9]);
        }
    }
    return !s->Fail();
}
#pragma code_seg()
