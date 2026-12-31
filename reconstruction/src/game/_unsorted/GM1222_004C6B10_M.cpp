#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern char vt_a80810[];
struct T6b10 { void* vt; char* mem; char* cur; char* end; int d; int Get(); };
struct Q6b10 {
    V1 V1 virtual void Release(); V16 V16 V1 V1 virtual bool GetIf(int, unsigned, void**);
    V4 V1 V1 V1 virtual void f45(T6b10*); V1 virtual int f47();
};
struct W6b10 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void f4(int);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void f15(int); };
#pragma code_seg(".text$004C6B10")
bool __cdecl FUN_004c6b10(Q6b10* p1, int id, W6b10* w, int* out)
{
    bool r = false;
    if (p1 && p1->GetIf(id, 0x231a1c57, (void**)&p1)) {
        T6b10 t;
        t.mem = 0;
        t.cur = 0;
        t.end = 0;
        char* m = (char*)RZSTLAlloc(8);
        t.end = m + 8;
        t.mem = m;
        t.cur = m;
        *m = 0;
        t.vt = vt_a80810;
        t.d = 0;
        int v = p1->f47();
        *out = v;
        w->f15(v);
        p1->f45(&t);
        w->f4(t.Get());
        p1->Release();
        r = true;
        t.vt = vt_a80810;
        if (t.mem)
            RZSTLFree(t.mem);
    }
    return r;
}
#pragma code_seg()





