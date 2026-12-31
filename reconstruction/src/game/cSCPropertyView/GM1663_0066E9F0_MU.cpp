#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#endif
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct O15Key_0066E9F0 { unsigned t, g, i; };
struct O15Data_0066E9F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int GetSize(); };
struct O15Buf_0066E9F0 { int a; O15Data_0066E9F0* data; char rest[0x1c]; void Ctor(int); void SetResKey(const O15Key_0066E9F0*); bool Load(); void Dtor(); int _pad_prm[3]; };
struct O15Str_0066E9F0 { void** vt; char* b; char* e; char* c; int x; };
extern void* g_a80810_0066E9F0[];
struct O15Win_0066E9F0 { V4 V1 virtual void SetFlag(int, int); V16 V4 V4 V1 V1 V1 virtual void Init(); V1 virtual void SetText(void*); };
struct O15Wcm_0066E9F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual O15Win_0066E9F0* Create(int, int, void*, void*, int, int); };
O15Wcm_0066E9F0* __cdecl O15WCM_0066E9F0();
#pragma code_seg(".text$0066E9F0")
void __cdecl O15Create_0066E9F0(O15Win_0066E9F0** out, unsigned inst, unsigned grp, int id, void* text)
{
    O15Buf_0066E9F0 buf;
    buf.Ctor(0);
    O15Str_0066E9F0 s;
    s.b = 0;
    s.e = 0;
    s.c = 0;
    char* m = (char*)RZSTLAlloc(8);
    s.b = m;
    s.e = m;
    s.c = m + 8;
    *m = 0;
    s.vt = g_a80810_0066E9F0;
    s.x = 0;
    if (inst && grp)
    {
        O15Key_0066E9F0 k;
        k.t = 0;
        k.g = grp;
        k.i = inst;
        buf.SetResKey(&k);
        buf.Load();
    }
    O15Win_0066E9F0* w;
    O15Data_0066E9F0* d = buf.data;
    if (d)
    {
        O15Wcm_0066E9F0* c = O15WCM_0066E9F0();
        w = c->Create(2, id, &s, d, d->GetSize(), 0);
        *out = w;
    }
    else
    {
        w = O15WCM_0066E9F0()->Create(2, id, text, 0, 0, 0);
        *out = w;
    }
    (*out)->Init();
    (*out)->SetFlag(0x100, 1);
    (*out)->SetFlag(0x200, 0);
    (*out)->SetFlag(0x400, 0);
    (*out)->SetText(text);
    s.vt = g_a80810_0066E9F0;
    if (s.b)
    {
        RZSTLFree(s.b);
    }
    buf.Dtor();
}
#pragma code_seg()


