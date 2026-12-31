// 006C26D0 LotSC_006C26D0::SetCondition: compare written as c != f80 (operand order), old read inside the branch; SetOld takes unsigned
struct RC_006C26D0 { virtual void Q_006C26D0(); virtual void AddRef(); virtual void Release(); };
struct Mk_006C26D0 : RC_006C26D0 { Mk_006C26D0* Make(void* lot); };   // 0x6C2450 (ctor into pool memory)
struct PoolB_006C26D0 { int a, b; void* freel; int cnt; };
struct Pool_006C26D0 { int pad; PoolB_006C26D0* b; void* Grow_006C26D0();   // 0x90CF9A
    __forceinline void* Alloc() { void* p = b->freel; if (!p) p = Grow_006C26D0(); b->freel = *(void**)p; b->cnt++; return p; } };
extern Pool_006C26D0 G_pool_006C26D0;   // 0xB0D3AC
void* __cdecl New_009133da_006C26D0(unsigned);
struct Ev_006C26D0 : RC_006C26D0 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetOld(unsigned v);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void SetNew(unsigned v);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void SetId(int v);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void SetObj(Mk_006C26D0* m);
    char evpad[0x28];
    Ev_006C26D0();   // 0x9134D6
    void* operator new(unsigned n) { return New_009133da_006C26D0(n); }
};
struct Disp_006C26D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Post(Ev_006C26D0* e, int z); };
extern Disp_006C26D0* g_disp_006C26D0;   // 0xB43CCC
struct Q68_006C26D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual int Get68(); };
struct Sim_006C26D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual Q68_006C26D0* GetQ(); };
extern Sim_006C26D0* g_sim_006C26D0;     // 0xB43D5C
struct LotSC_006C26D0 {
    char pad[0x38]; int f38; int f3c; char pad_0x40[0x7f - 0x40]; unsigned char f7f; unsigned char f80;
    void SetCondition(unsigned c);
};
#pragma code_seg(".text$006C26D0")
void LotSC_006C26D0::SetCondition(unsigned c)
{
    if (c != f80)
    {
        unsigned char old = f80;
        f80 = (unsigned char)c;
        if (f7f == 4)
            f38 = g_sim_006C26D0->GetQ()->Get68();
        Mk_006C26D0* m = ((Mk_006C26D0*)G_pool_006C26D0.Alloc())->Make(this);
        if (m) m->AddRef();
        Ev_006C26D0* e = new Ev_006C26D0;
        if (e) e->AddRef();
        e->SetType(0xe99b3d4d);
        e->SetObj(m);
        e->SetOld(old);
        e->SetNew(f80);
        e->SetId(f3c);
        g_disp_006C26D0->Post(e, 0);
        e->Release();
        if (m) m->Release();
    }
}
#pragma code_seg()
