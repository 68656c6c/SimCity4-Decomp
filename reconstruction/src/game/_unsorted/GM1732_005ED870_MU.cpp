//@@block 005ED870
struct G136S_005ED870_005ED870 { float a, b; int c, d[6]; G136S_005ED870_005ED870() : a(0), b(0) {} };
struct G136I_005ED870_005ED870 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void M34(int, G136S_005ED870_005ED870*);
    virtual void M38(int, G136S_005ED870_005ED870*);
};
struct G136C_005ED870_005ED870 {
    char pad_0xad[0x6c];
    int f6c;
    char pad_0x70[0x7c - 0x70];
    int f7c;
    char pad_0x80[0x9c - 0x80];
    G136I_005ED870_005ED870* f9c;
    void SetDecalSize(int v);
};
#pragma code_seg(".text$005ED870")
void G136C_005ED870_005ED870::SetDecalSize(int v)
{
    f7c = v;
    if (f9c)
    {
        G136S_005ED870_005ED870 s;


        f9c->M38(f6c, &s);
        s.c = f7c;
        f9c->M34(f6c, &s);
    }
}
#pragma code_seg()



