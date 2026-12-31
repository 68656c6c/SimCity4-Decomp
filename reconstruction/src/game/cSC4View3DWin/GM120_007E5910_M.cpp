struct G120O_007E5910 {
    virtual void v0(); virtual void AddRef(); virtual void Release();
    G120O_007E5910 *Ctor_004D9430(unsigned a, unsigned b);
};
struct G120_007E5910 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void z0();
    virtual void Add(G120O_007E5910 *o, int k);
    void M(unsigned a, unsigned b);
};
#pragma code_seg(".text$007E5910")
void G120_007E5910::M(unsigned a, unsigned b)
{
    void *m = operator new(0x130);
    G120O_007E5910 *o = m ? ((G120O_007E5910 *)m)->Ctor_004D9430(a, b) : 0;
    o->AddRef();
    Add(o, 2);
    o->Release();
}
#pragma code_seg()
