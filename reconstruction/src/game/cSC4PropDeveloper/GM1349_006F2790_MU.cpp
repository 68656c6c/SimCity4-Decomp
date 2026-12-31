typedef unsigned long long ulonglong_006F2790;
typedef signed char sbyte_006F2790;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: __ZThn4_N19cSC4WealthRequester14QueryInterfaceEmPPv (mac 006444b8, fp) */

struct Sa_6F2790_006F2790 {
    virtual void vfn_0x00(); virtual void s1(); virtual void s2(); virtual void vfn_0x0c();
    virtual void s4_006F2790();
    virtual int Create(unsigned clsid, unsigned iid, void *o); };
struct Sb_6F2790_006F2790 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_6F2790_006F2790 { Sb_6F2790_006F2790 *p; void F00411870_006F2790(); };
Sa_6F2790_006F2790 *__cdecl GetSrv_8793EC_6F2790_006F2790();
extern Sb_6F2790_006F2790 *g_B207E4_6F2790_006F2790;
#define GETALLOC_6F2790_006F2790() if (!g_B207E4_6F2790_006F2790) { Hold_6F2790_006F2790 h; h.p = 0; Sa_6F2790_006F2790 *s = GetSrv_8793EC_6F2790_006F2790(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_6F2790_006F2790 = h.p; h.F00411870_006F2790(); }
struct Qi_6F2790_006F2790 { virtual bool q0_006F2790(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Set(int b); };
struct U_6F2790_006F2790 { virtual bool QI(unsigned iid, void *o); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void *Props(); };
struct Nd_6F2790_006F2790 { Nd_6F2790_006F2790 *next, *prev; U_6F2790_006F2790 *val; };
struct Ls_6F2790_006F2790 { Nd_6F2790_006F2790 *h; void Dtor_00413e60(); };
struct Lot_6F2790_006F2790 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void vfn_0x80();
    virtual char State(); };
struct Mgr_6F2790_006F2790 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Get(Ls_6F2790_006F2790 *l, Lot_6F2790_006F2790 *lot); };
bool __cdecl GetPropertyValue_5FD3C0_006F2790(void *p, unsigned id, char *v);
struct PD_6F2790_006F2790 {
    char unknown_0x00[0xa14];
    Mgr_6F2790_006F2790 *mgr;
    void UpdateLotStateProps(Lot_6F2790_006F2790 *lot);
};
#pragma code_seg(".text$006F2790")
void PD_6F2790_006F2790::UpdateLotStateProps(Lot_6F2790_006F2790 *lot)
{
    char st = lot->State();
    Ls_6F2790_006F2790 l;
    l.h = 0;
    GETALLOC_6F2790_006F2790();
    Nd_6F2790_006F2790 *t = (Nd_6F2790_006F2790 *)g_B207E4_6F2790_006F2790->Alloc(0xc);
    t->next = t;
    t->prev = t;
    l.h = t;
    mgr->Get(&l, lot);
    Nd_6F2790_006F2790 *hd = l.h;
    Nd_6F2790_006F2790 *n = hd->next;
    if (n != hd)
    {
        do
        {
            U_6F2790_006F2790 *u = n->val;
            char v;
            if (GetPropertyValue_5FD3C0_006F2790(u->Props(), 0x6a5e0727, &v))
            {
                Qi_6F2790_006F2790 *qq;
                if (u->QI(0xe9793a65, &qq))
                {
                    bool f = v != st;
                    qq->Set(f);
                    qq->Release();
                }
            }
            u->Release();
            n = n->next;
        }
        while (n != hd);
    }
    l.Dtor_00413e60();
    Nd_6F2790_006F2790 *h2 = l.h;
    GETALLOC_6F2790_006F2790();
    g_B207E4_6F2790_006F2790->Free(h2);
}
#pragma code_seg()











