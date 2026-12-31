struct Inst48;
struct Mgr48 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Has(Inst48* x); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void Change(Inst48* x, int mode); };
struct List48 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual unsigned Count(); virtual void Get(Inst48** out, unsigned* n); };
struct Occ48 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Update();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual List48* GetModels(); };
extern "C" void __cdecl DelArr48(void* p);
struct Alloc48 {
    int tag; Inst48** heap; Inst48* buf[10];
    __forceinline Alloc48() : tag(-1), heap(0) {}
    Inst48** New(unsigned n);
    __forceinline ~Alloc48() { if (tag != -1 && heap) DelArr48(heap); }
};
struct MM48 { char unknown_0x00[0x14]; Mgr48* mgr; bool ChangeModels(Occ48* o, int flag, int mode); };
#pragma code_seg(".text$0048F290")
bool MM48::ChangeModels(Occ48* o, int flag, int mode)
{
    if (mode == 0) mode = 3;
    if (flag == 0) o->Update();
    List48* l = o->GetModels();
    if (l) {
        l->AddRef();
        unsigned n = l->Count();
        if (n) {
            Alloc48 a;
            Inst48** arr = a.New(n);
            l->Get(arr, &n);
            for (unsigned i = 0; i < n; i++) {
                Inst48* x = arr[i];
                if (mgr->Has(x)) mgr->Change(x, mode);
            }
        }
        l->Release();
        return true;
    }
    return false;
}
#pragma code_seg()






