#define D1_0067E3E0(n) virtual void n();
#define D4_0067E3E0(n) D1_0067E3E0(n##a) D1_0067E3E0(n##b) D1_0067E3E0(n##c) D1_0067E3E0(n##d)
#define D16_0067E3E0(n) D4_0067E3E0(n##a) D4_0067E3E0(n##b) D4_0067E3E0(n##c) D4_0067E3E0(n##d)
struct Strm397a_0067E3E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void b();
    virtual void w(char *, int); };
struct Sv397a_0067E3E0 {
    void *vt; char *b, *e, *c; int x;
    void FUN_00407fa0(const char *, const char *, Strm397a_0067E3E0 **);
    int FUN_00408480(const char *);
    void FUN_00408a70(char *, int, void *);
};
struct C397a_0067E3E0 { D16_0067E3E0(a) D16_0067E3E0(b) D16_0067E3E0(c) D4_0067E3E0(d) D1_0067E3E0(e) D1_0067E3E0(f) D1_0067E3E0(g) virtual void v55(void *); D16_0067E3E0(h) D1_0067E3E0(i) virtual int *v73(); };
struct Bq397a_0067E3E0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void b();
    virtual C397a_0067E3E0 *v5(); };
struct Aq397a_0067E3E0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void c();
    virtual Bq397a_0067E3E0 *v9(int); };
struct Sub397a_0067E3E0 { void FUN_0093878e(Strm397a_0067E3E0 *); };
void RZSTLFree(void *block);
void *RZSTLAlloc(unsigned size);
void FUN_0090f574_0067E3E0(Sv397a_0067E3E0 *, const char *, int);
struct cSCResExemplarCohort_0067E3E0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void c();
    virtual Aq397a_0067E3E0 *v9();
    Sub397a_0067E3E0 sub;
    bool DebugInstanceTag(Strm397a_0067E3E0 *out);
};
#pragma code_seg(".text$0067E3E0")
struct Str397_0067E3E0 { char *b, *e, *c; void FUN_00407fa0(const char *, const char *, Strm397a_0067E3E0 **); void FUN_00408a70(char *, char *, void *); };
bool cSCResExemplarCohort_0067E3E0::DebugInstanceTag(Strm397a_0067E3E0 *out)
{
    Sv397a_0067E3E0 a;
    a.b = 0;
    a.e = 0;
    a.c = 0;
    ((Str397_0067E3E0 *)&a.b)->FUN_00407fa0(" Exemplar Cohort ", "", &out);
    Strm397a_0067E3E0 *s = out;
    a.vt = (void *)0xa80810;
    a.x = 0;
    sub.FUN_0093878e(s);
    s->w(a.b, a.e - a.b);
    Bq397a_0067E3E0 *bq = v9()->v9(0x10);
    if (bq != 0)
    {
        int *p = bq->v5()->v73();
        if (*p != 0)
        {
            Sv397a_0067E3E0 t;
            t.FUN_00408480("(Unknown)");
            ((Str397_0067E3E0 *)&a.b)->FUN_00408a70(t.b, t.e, &out);
            if (t.b != 0)
            {
                RZSTLFree(t.b);
            }
        }
        else
        {
            Sv397a_0067E3E0 t;
            t.FUN_00408480("(Other)");
            char *tb = t.b;
            ((Str397_0067E3E0 *)&a.b)->FUN_00408a70(tb, t.e, &out);
            if (tb != 0)
            {
                RZSTLFree(tb);
            }
        }
        s->w(a.b, a.e - a.b);
    }
    bq = v9()->v9(0x20);
    if (bq != 0)
    {
        bq->v5()->v55(&a);
        Sv397a_0067E3E0 z;
        z.b = 0;
        z.e = 0;
        z.c = 0;
        char *m = (char *)RZSTLAlloc(8);
        z.b = m;
        z.e = m;
        z.c = m + 8;
        *m = 0;
        z.vt = (void *)0xa80810;
        z.x = 0;
        FUN_0090f574_0067E3E0(&z, " '%s'", (int)a.b);
        s->w(z.b, z.e - z.b);
        z.vt = (void *)0xa80810;
        if (z.b)
        {
            RZSTLFree(z.b);
        }
    }
    a.vt = (void *)0xa80810;
    if (a.b != 0)
    {
        RZSTLFree(a.b);
    }
    return true;
}
#pragma code_seg()
