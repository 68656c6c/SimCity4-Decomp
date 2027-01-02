void RZSTLFree(void *block);
struct MObj {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int Type();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual int Get(int); };
struct UVec { unsigned *b; unsigned *e; unsigned *c; };
void FUN_00496c90(UVec *v, int, int, int, int, int, int, int, int, int, int);
#pragma code_seg(".text$00497180")
unsigned GetModelInstanceID(MObj *o, int p2, int p3, int p4, int p5, int p6, int p7)
{
    UVec v;
    v.b = 0; v.e = 0; v.c = 0;
    int t = o->Type();
    FUN_00496c90(&v, 0, t, o->Get(0x80), p2, p3, p4, p5, 0, p6, p7);
    if (v.b == v.e) {
        if (v.b) RZSTLFree(v.b);
        return 0;
    }
    unsigned r = *v.b;
    RZSTLFree(v.b);
    return r;
}
#pragma code_seg()




