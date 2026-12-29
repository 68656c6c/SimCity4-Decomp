//@@block 00673CF0
typedef unsigned int uint;
extern "C" void* FUN_0090cf54_00673CF0(uint);
extern "C" void FUN_0090cf63_00673CF0(void*);
extern "C" void FUN_00913dde_00673CF0(void*);
template <class T> struct W_prmw_00673CF0 { T v; W_prmw_00673CF0() {} W_prmw_00673CF0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00673CF0 &operator=(T x) { v = x; return *this; } };
struct SS_00673CF0 { char* b; char* e; char* c; void Range(char*, char*, char*); };
struct Str_00673CF0 { void* vt; SS_00673CF0 s; int rc; };
extern "C" SS_00673CF0* FUN_0041e270_00673CF0(SS_00673CF0*, SS_00673CF0*, const char*);
extern "C" void FUN_0090f574_00673CF0(Str_00673CF0*, const char*, ...);
struct Ini_00673CF0 { char d[0x3c]; Ini_00673CF0(); ~Ini_00673CF0(); void SetPath(Str_00673CF0*); char Has(Str_00673CF0*); char Enum(Str_00673CF0*, void*, int); };
struct TN_00673CF0 { int color; TN_00673CF0* parent; TN_00673CF0* left; TN_00673CF0* right; char pad_0x10[0x40]; uint type; char pad_0x54[0x14]; uint id; };
extern char PTR_FUN_00a80810_00673CF0;
extern Str_00673CF0 DAT_00b4693c_00673CF0;
extern char DAT_00b468f0_00673CF0;
void FUN_00672360_00673CF0(); void FUN_00672cd0_00673CF0(); void FUN_00672670_00673CF0(); void FUN_00671140_00673CF0(); void FUN_00673a70_00673CF0(); void FUN_00673bb0_00673CF0();
struct M1_00673CF0 { TN_00673CF0* h; int n; void Erase(TN_00673CF0*); };
struct M2_00673CF0 { TN_00673CF0* h; int n; void Erase(TN_00673CF0*); };
struct M3_00673CF0 { TN_00673CF0* h; int n; void Erase(TN_00673CF0*); TN_00673CF0** Find(TN_00673CF0**, uint*); };
struct M4_00673CF0 { TN_00673CF0* h; W_prmw_00673CF0<int> n; void Erase(TN_00673CF0*); TN_00673CF0** Find(TN_00673CF0**, uint*); };
extern M1_00673CF0 DAT_00b4690c_00673CF0; extern M2_00673CF0 DAT_00b46918_00673CF0; extern M3_00673CF0 DAT_00b468f4_00673CF0; extern M4_00673CF0 DAT_00b46900_00673CF0;
#define CLR_00673CF0(m) if (m.n != 0) { m.Erase(m.h->parent); m.h->left = m.h; m.h->parent = 0; m.h->right = m.h; m.n = 0; }
#define SEC_00673CF0(name, fn) FUN_0090f574_00673CF0(&s, name); if (ini.Has(&s)) ini.Enum(&s, fn, 0);
#pragma code_seg(".text$00673CF0")
void processINI_00673CF0()
{
    Str_00673CF0 s;
    s.s.b = 0;
    s.s.e = 0;
    s.s.c = 0;
    char* p = (char*)FUN_0090cf54_00673CF0(8);
    s.s.c = p + 8;
    s.s.b = p;
    s.s.e = p;
    *p = 0;
    s.vt = &PTR_FUN_00a80810_00673CF0;
    s.rc = 0;
    {
        Ini_00673CF0 ini;
        if (DAT_00b4693c_00673CF0.s.b == DAT_00b4693c_00673CF0.s.e)
        {
            Str_00673CF0 d;
            d.s.b = 0;
            d.s.e = 0;
            d.s.c = 0;
            char* q = (char*)FUN_0090cf54_00673CF0(8);
            d.s.b = q;
            d.s.e = q;
            d.s.c = q + 8;
            *q = 0;
            d.vt = &PTR_FUN_00a80810_00673CF0;
            d.rc = 0;
            FUN_00913dde_00673CF0(&d);
            SS_00673CF0 t;
            SS_00673CF0* r = FUN_0041e270_00673CF0(&t, &d.s, "Sys\\Ingred.ini");
            Str_00673CF0 f;
            char al;
            f.s.b = 0;
            f.s.e = 0;
            f.s.c = 0;
            f.s.Range(r->b, r->e, &al);
            f.vt = &PTR_FUN_00a80810_00673CF0;
            f.rc = 0;
            Str_00673CF0* a_941 = &f;
            ini.SetPath(a_941);
            f.vt = &PTR_FUN_00a80810_00673CF0;
            if (f.s.b)
            {
                FUN_0090cf63_00673CF0(f.s.b);
            }
            if (t.b)
            {
                FUN_0090cf63_00673CF0(t.b);
            }
            *(&d.vt) = &PTR_FUN_00a80810_00673CF0;
            if (d.s.b)
            {
                FUN_0090cf63_00673CF0(d.s.b);
            }
        }
        else
        {
            ini.SetPath(&DAT_00b4693c_00673CF0);
        }
        CLR_00673CF0(DAT_00b4690c_00673CF0)
  CLR_00673CF0(DAT_00b46918_00673CF0)
  SEC_00673CF0("Aliases", FUN_00672360_00673CF0)
  SEC_00673CF0("ExemplarFilters", FUN_00672cd0_00673CF0)
  SEC_00673CF0("Properties", FUN_00672670_00673CF0)
  SEC_00673CF0("ResKeyTableEditorDefaults", FUN_00671140_00673CF0)
  CLR_00673CF0(DAT_00b468f4_00673CF0)
  CLR_00673CF0(DAT_00b46900_00673CF0)
  TN_00673CF0* x = DAT_00b4690c_00673CF0.h->left;
        if (x != DAT_00b4690c_00673CF0.h)
        {
            do
            {
                if (x->type == 0x67c3501e)
                {
                    uint* idp = &x->id;
                    FUN_0090f574_00673CF0(&s, "Uint8ValueMap_0x%08X", x->id);
                    if (ini.Has(&s))
                    {
                        TN_00673CF0* it;
                        DAT_00b468f4_00673CF0.Find(&it, idp);
                        it = it;
                        if (it == DAT_00b468f4_00673CF0.h)
                        {
                            ini.Enum(&s, FUN_00673a70_00673CF0, *idp);
                        }
                    }
                }
                if (x->type == 0xa73a2f21)
                {
                    uint* idp = &x->id;
                    FUN_0090f574_00673CF0(&s, "Uint32ValueMap_0x%08X", x->id);
                    if (ini.Has(&s))
                    {
                        TN_00673CF0* it;
                        DAT_00b46900_00673CF0.Find(&it, idp);
                        if (it == DAT_00b46900_00673CF0.h)
                        {
                            ini.Enum(&s, FUN_00673bb0_00673CF0, *idp);
                        }
                    }
                }
                TN_00673CF0* n = x;
                if (n->right != 0)
                {
                    n = n->right;
                    while (n->left != 0)
                    {
                        n = n->left;
                    }
                }
                else
                {
                    TN_00673CF0* p = n->parent;
                    while (n == p->right)
                    {
                        n = p;
                        p = p->parent;
                    }
                    if (n->right != p)
                    {
                        n = p;
                    }
                }
                x = n;
            }
            while (x != DAT_00b4690c_00673CF0.h);
        }
        DAT_00b468f0_00673CF0 = 1;
    }
    s.vt = &PTR_FUN_00a80810_00673CF0;
    if (s.s.b)
    {
        FUN_0090cf63_00673CF0(s.s.b);
    }
}
#pragma code_seg()


