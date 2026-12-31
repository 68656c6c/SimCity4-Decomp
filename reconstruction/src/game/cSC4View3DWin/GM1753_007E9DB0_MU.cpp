struct RK_007E9DB0 { unsigned a, b, c; };
struct Holder_007E9DB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void* Props(); };
struct RM_007E9DB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(RK_007E9DB0*, unsigned, Holder_007E9DB0**, int, int); };
extern RM_007E9DB0* DAT_00b43ca8_007E9DB0;
struct S { void* vp; char* b; char* e; char* c; int x; };
extern void* PTR_FUN_00a80810_007E9DB0;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
char FUN_005fd480_007E9DB0(void*, unsigned, unsigned*);
char FUN_005fd570_007E9DB0(void*, unsigned, S*);
struct Eff_007E9DB0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    char unknown_0x04[0xb0];
    Eff_007E9DB0(Holder_007E9DB0*);
    static void* operator new(unsigned n) { return ::operator new(n); }
    void FUN_004bb590(char*);
    void FUN_004bb160(unsigned);
    void FUN_00580460(unsigned);
};
struct Torch_007E9DB0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    char unknown_0x04[0x7c];
    Torch_007E9DB0();
    static void* operator new(unsigned n) { return ::operator new(n); }
};
struct View_007E9DB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void SetInput_007E9DB0(void*, int);
    void Invoke(unsigned id);
};
#pragma code_seg(".text$007E9DB0")
void View_007E9DB0::Invoke(unsigned id) {
    if (id != 0xa9de8784) {
        RK_007E9DB0 key;
        Holder_007E9DB0* h;
        key.a = 0x6534284a;
        key.b = 0x29b6c670;
        key.c = id;
        h = 0;
        if (DAT_00b43ca8_007E9DB0->Get(&key, 0xa52160f5, &h, 0, 0)) {
            void* pr = h->Props();
            unsigned y;
            unsigned x = 0;
            S s;
            s.b = 0;
            s.e = 0;
            s.c = 0;
            char* m = (char*)RZSTLAlloc(8);
            s.b = m;
            s.e = m;
            s.c = m + 8;
            *m = 0;
            s.vp = &PTR_FUN_00a80810_007E9DB0;
            s.x = 0;
            FUN_005fd480_007E9DB0(pr, 0x4a08c701, &x);
            Eff_007E9DB0* p;
            if (FUN_005fd570_007E9DB0(pr, 0x4a08c700, &s)) {
                p = new Eff_007E9DB0(h);
                if (p) p->AddRef();
                SetInput_007E9DB0(p, 2);
                p->FUN_004bb590(s.b);
                if (x) p->FUN_00580460(x);
                if (p) p->Release();
            } else if (FUN_005fd480_007E9DB0(pr, 0x4a08c702, &y)) {
                p = new Eff_007E9DB0(h);
                if (p) p->AddRef();
                SetInput_007E9DB0(p, 2);
                p->FUN_004bb160(y);
                if (x) p->FUN_00580460(x);
                if (p) p->Release();
            }
            s.vp = &PTR_FUN_00a80810_007E9DB0;
            if (s.b) RZSTLFree(s.b);
        }
        if (h) {
            h->Release();
            return;
        }
    } else {
        Torch_007E9DB0* t = new Torch_007E9DB0;
        t->AddRef();
        SetInput_007E9DB0(t, 2);
        t->Release();
    }
}
#pragma code_seg()








