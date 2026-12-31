#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
#ifndef GM860_PNEW
#define GM860_PNEW
inline void* __cdecl operator new(unsigned int, void* p) throw() { return p; }
#endif
struct LC_49C3 { char d[0x34]; LC_49C3(const LC_49C3&); };
struct LV_49C3 {
    LC_49C3* b; LC_49C3* e; LC_49C3* cap;
    void erase(LC_49C3*, LC_49C3*);
    void reserve(int);
    void ins(LC_49C3* pos, const LC_49C3* v, char* tag, int, int);
    __forceinline void push_back(const LC_49C3& v) {
        if (e != cap) { new (e) LC_49C3(v); ++e; }
        else { char t; ins(e, &v, &t, 1, 1); }
    }
};
struct D_49C3 { int p0; LV_49C3 v; int m10; int m14; };
struct AR_49C3 { LC_49C3* b; };
struct S_49C3 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int F3(); virtual void F4(int*);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual int F22(); virtual AR_49C3* F23(); };
struct T_49C3 { char p[0x190]; S_49C3* src; char pad_0x194[0x1ec - 0x194]; D_49C3* dst; void F(); };
#pragma code_seg(".text$0049C3A0")
void T_49C3::F()
{
    if (src)
    {
        D_49C3* d = dst;
        S_49C3* c_25 = src;
        d->m10 = c_25->F3();
        src->F4(&dst->m14);
        int n = src->F22();
        LV_49C3* pv = &dst->v;
        pv->erase(pv->b, pv->e);
        if (n > 0)
        {
            dst->v.reserve(n);
            AR_49C3* a = src->F23();
            for (int i = 0; i < n; i++)
            {
                dst->v.push_back(a->b[i]);
            }
        }
    }
}
#pragma code_seg()




