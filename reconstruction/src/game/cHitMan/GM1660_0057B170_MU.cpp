template <class T> struct W_prmw_0057B170 { T v; W_prmw_0057B170() {} W_prmw_0057B170(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0057B170 &operator=(T x) { v = x; return *this; } };
struct Sa_0057B170 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_0057B170 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_0057B170 { Sb_0057B170 *p; void F00411870_0057B170(); };
Sa_0057B170 *__cdecl GetSrv_8793EC_0057B170();
extern Sb_0057B170 *g_B207E4_0057B170;
#define GETALLOC_0057B170() if (!g_B207E4_0057B170) { Hold_0057B170 h; h.p = 0; Sa_0057B170 *s = GetSrv_8793EC_0057B170(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_0057B170 = h.p; h.F00411870_0057B170(); }
struct U { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Nd_0057B170 { Nd_0057B170 *next, *prev; U *val; };
struct Ls_0057B170 { Nd_0057B170 *h; void Dtor_00413e60(); };
struct V2_0057B170 { int x, y; };
struct T1 {
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void vfn_0x18();
    virtual bool Chk(int a, int b); };
struct O1_0057B170 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual T1 *Get(); };
extern O1_0057B170 *g_B43D7C_0057B170;
struct O3_0057B170 {
    virtual void oaA0(); virtual void oaA1(); virtual void oaA2(); virtual void oaA3();
    virtual void oaB0(); virtual void oaB1(); virtual void oaB2(); virtual void oaB3();
    virtual void oaC0(); virtual void oaC1(); virtual void oaC2(); virtual void oaC3();
    virtual void oaD0(); virtual void oaD1(); virtual void oaD2(); virtual void oaD3();
    virtual void obA0(); virtual void obA1(); virtual void obA2(); virtual void obA3();
    virtual void obB0(); virtual void obB1(); virtual void obB2(); virtual void obB3();
    virtual void obC0(); virtual void obC1(); virtual void obC2(); virtual void obC3();
    virtual void obD0(); virtual void obD1(); virtual void obD2(); virtual void obD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual void Find(Ls_0057B170 *l, V2_0057B170 *a, V2_0057B170 *b, unsigned id, int n); };
extern O3_0057B170 *g_B43D0C_0057B170;
struct Cm_0057B170 { float FUN_005f4250(float f); };
struct Rn_0057B170 { double FUN_00913761(double a, double b); int FUN_00913696(); };
struct Th_0057B170 {
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5();
    virtual bool Proc_0057B170(U *u, int a, int b, bool c);
    char unknown_0x04[0xc]; Rn_0057B170 rn; char unknown_0x11[0x2c]; W_prmw_0057B170<unsigned> id; char unknown_0x44[0x68]; Cm_0057B170 cm;
    bool F(int p1, int p2, char p3, int p4, int p5);
};
#pragma code_seg(".text$0057B170")
bool Th_0057B170::F(int p1, int p2, char p3, int p4, int p5)
{
    bool res = false;
    float f = cm.FUN_005f4250((float)g_B43D7C_0057B170->Get()->Chk(p1, p2));
    if (p3 && f < (float)rn.FUN_00913761(0.0, 1.0e+02))
    {
        return false;
    }
    else
    {
        if (p5 == 0)
        {
            Rn_0057B170 c_253 = rn;
            p5 = rn.FUN_00913696();
        }
    }
    Ls_0057B170 l;
    l.h = 0;
    GETALLOC_0057B170();
    Nd_0057B170 *t = (Nd_0057B170 *)g_B207E4_0057B170->Alloc(0xc);
    t->next = t;
    t->prev = t;
    l.h = t;
    V2_0057B170 c1;
    V2_0057B170 c2;
    c2.x = p1;
    c2.y = p2;
    c1.x = p1;
    c1.y = p2;
    g_B43D0C_0057B170->Find(&l, &c2, &c1, id, -1);
    Nd_0057B170 *hd = l.h;
    Nd_0057B170 *n = hd->next;
    if (n != hd)
    {
        do
        {
            U *u = (n->val);
            if (Proc_0057B170(u, p4, p5, (((char)p4 == 0))))
            {
                res = true;
            }
            u->Release();
            n = n->next;
        }
        while (n != l.h);
    }
    l.Dtor_00413e60();
    Nd_0057B170 *h2 = l.h;
    GETALLOC_0057B170();
    g_B207E4_0057B170->Free(h2);
    return res;
}
#pragma code_seg()


