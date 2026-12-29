//@@block 007E9DB0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct RK_007E9DB0 { unsigned a, b, c; };
struct Holder_007E9DB0 { V1 V1 virtual void Release(); V4 virtual void* Props(); };
struct RM_007E9DB0 { V1 V1 V1 virtual bool Get(RK_007E9DB0*, unsigned, Holder_007E9DB0**, int, int); };
extern RM_007E9DB0* DAT_00b43ca8_007E9DB0;
struct S { void* vp; char* b; char* e; char* c; int x; };
extern void* PTR_FUN_00a80810_007E9DB0;
void* FUN_0090cf54_007E9DB0(unsigned);
void FUN_0090cf63_007E9DB0(void*);
char FUN_005fd480_007E9DB0(void*, unsigned, unsigned*);
char FUN_005fd570_007E9DB0(void*, unsigned, S*);
void* FUN_005e55e0_007E9DB0(unsigned);
struct Eff_007E9DB0 {
    V1 virtual void AddRef(); virtual void Release();
    char pad_0xad[0xb0];
    Eff_007E9DB0(Holder_007E9DB0*);
    static void* operator new(unsigned n) { return FUN_005e55e0_007E9DB0(n); }
    void FUN_004bb590(char*);
    void FUN_004bb160(unsigned);
    void FUN_00580460(unsigned);
};
struct Torch_007E9DB0 {
    V1 virtual void AddRef(); virtual void Release();
    char pad_0xad[0x7c];
    Torch_007E9DB0();
    static void* operator new(unsigned n) { return FUN_005e55e0_007E9DB0(n); }
};
struct View_007E9DB0 {
    V16 V4 V4 V1 virtual void SetInput_007E9DB0(void*, int);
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
            char* m = (char*)FUN_0090cf54_007E9DB0(8);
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
            if (s.b) FUN_0090cf63_007E9DB0(s.b);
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








