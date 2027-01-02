struct G5E_Wall { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned Mask(); };
struct G5E_Obj { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void F2c(); };
struct G5E_Occ { virtual bool QI(unsigned, void**);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual G5E_Obj* F4c(); };
bool FUN_005e3400(G5E_Occ*, G5E_Wall*, int, bool, int);
#pragma code_seg(".text$005E3750")
bool AddRetainingWallModels(G5E_Occ* o, bool add, int p3)
{
    if (add) {
        G5E_Wall* w;
        if (o->QI(0x295d1162, (void**)&w)) {
            unsigned m = w->Mask();
            for (int i = 0; i < 4; i++) {
                if (m & (1 << i)) FUN_005e3400(o, w, i, true, p3);
            }
            w->Release();
        }
    } else {
        G5E_Obj* x = o->F4c();
        if (x) {
            x->AddRef();
            x->F2c();
            x->Release();
        }
    }
    return true;
}
#pragma code_seg()


