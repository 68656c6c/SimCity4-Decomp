extern char DAT_00a80810_0047F0B0[];
extern char DAT_00a8dcc4_0047F0B0[];
extern char DAT_00a8dcd2_0047F0B0[];
extern char DAT_00a8dcc0_0047F0B0[];
extern char DAT_00a8dcc2_0047F0B0[];
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct SB388s_0047F0B0 {
    char *s; char *f; char *e;
    void Init_00407fa0(const char *a, const char *b, char *c);
    void Assign_00408a70(char *a, char *b, char *c);
    void Append_004081d0(char *a, char *b, char *c);
    void * AppendR_0040ebc0(const char *, const char *, char *); };
struct RZ388s_0047F0B0 {
    void *vt; SB388s_0047F0B0 sb; unsigned rc;
    RZ388s_0047F0B0() { sb.s = 0; sb.f = 0; sb.e = 0; char *p = (char *)RZSTLAlloc(8); sb.s = p; sb.f = p; sb.e = p + 8; *p = 0; vt = DAT_00a80810_0047F0B0; rc = 0; }
    ~RZ388s_0047F0B0() { vt = DAT_00a80810_0047F0B0; if (sb.s) RZSTLFree(sb.s); } };
struct Src388s_0047F0B0 { virtual void v0_0047F0B0(); virtual void v1_0047F0B0(); virtual void v2_0047F0B0(); virtual void v3(); virtual void Get(RZ388s_0047F0B0 *r); };
struct W388s_0047F0B0 {
    virtual void aaaaaa(); virtual void aaaaab(); virtual void aaaaba(); virtual void aaaabb();
    virtual void aaabaa(); virtual void aaabab(); virtual void aaabba(); virtual void aaabbb();
    virtual void aabaaa(); virtual void aabaab(); virtual void aababa(); virtual void aababb();
    virtual void aabbaa(); virtual void aabbab(); virtual void aabbba(); virtual void aabbbb();
    virtual void abaaaa(); virtual void abaaab(); virtual void abaaba(); virtual void abaabb();
    virtual void ababaa(); virtual void ababab(); virtual void ababba(); virtual void ababbb();
    virtual void abbaaa(); virtual void abbaab(); virtual void abbaba(); virtual void abbabb();
    virtual void abbbaa(); virtual void abbbab(); virtual void abbbba(); virtual void abbbbb();
    virtual void baaaaa(); virtual void baaaab(); virtual void baaaba(); virtual void baaabb();
    virtual void baabaa(); virtual void baabab(); virtual void baabba(); virtual void baabbb();
    virtual void babaaa(); virtual void babaab(); virtual void bababa(); virtual void bababb();
    virtual void babbaa(); virtual void babbab(); virtual void babbba(); virtual void babbbb();
    virtual void bbaaaa(); virtual void bbaaab(); virtual void bbaaba(); virtual void bbaabb();
    virtual void bbabaa(); virtual void bbabab(); virtual void bbabba(); virtual void bbabbb();
    virtual void bbbaaa(); virtual void bbbaab(); virtual void bbbaba(); virtual void bbbabb();
    virtual void bbbbaa(); virtual void bbbbab(); virtual void bbbbba(); virtual void bbbbbb();
    virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
    virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
    virtual void vfn_0x120(); virtual void vfn_0x124();
    virtual void GetName_0047F0B0(RZ388s_0047F0B0 *r);
    virtual void eaaaa(); virtual void eaaab(); virtual void eaaba(); virtual void eaabb();
    virtual void eabaa(); virtual void eabab(); virtual void eabba(); virtual void eabbb();
    virtual void ebaaa(); virtual void ebaab(); virtual void ebaba(); virtual void ebabb();
    virtual void ebbaa(); virtual void ebbab(); virtual void ebbba(); virtual void ebbbb();
    virtual void f();
    virtual void Refresh_0047F0B0();
    char unknown_0x04[0x128];
    char flag;
    char pad_0x12d[0x190 - 0x12d];
    Src388s_0047F0B0 *src;
    void SetTitle();
};
#pragma code_seg(".text$0047F0B0")
void W388s_0047F0B0::SetTitle()
{
    RZ388s_0047F0B0 a;
    RZ388s_0047F0B0 b;
    char c;
    {
        struct { int pre; SB388s_0047F0B0 s; int post; } tt; SB388s_0047F0B0 &t = tt.s;
        t.s = 0; t.f = 0; t.e = 0;
        t.Init_00407fa0(DAT_00a8dcc4_0047F0B0, DAT_00a8dcd2_0047F0B0, &c);
        char *p = t.s;
        b.sb.Assign_00408a70(p, t.f, &c);
        if (p)
            RZSTLFree(p);
    }
    src->Get(&a);
    b.sb.Append_004081d0(a.sb.s, a.sb.f, &c);
    if (flag)
    {
        b.sb.AppendR_0040ebc0(DAT_00a8dcc0_0047F0B0, DAT_00a8dcc2_0047F0B0, &c);
    }
    GetName_0047F0B0(&b);
    Refresh_0047F0B0();
}
#pragma code_seg()

