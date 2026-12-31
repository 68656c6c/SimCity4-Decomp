typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a856cc;

/* mac: cSC4MySimAgentSimulator::DoMessage (mac 0054d89a, const) */

struct G1282I_0042FB40 { virtual void v0(); virtual void AddRef(); };
struct G1282B_0042FB40 { char p[12]; void Sub_004089b0(void *a, int b, int c, void *d); };
struct G1282O_0042FB40 {
    void *vt0; G1282I_0042FB40 *a; int f8; int fc; int f10;
    void *vt; G1282B_0042FB40 bb; int f24; int f28; char c;
    G1282O_0042FB40 *F(G1282O_0042FB40 *src);
};
#pragma code_seg(".text$0042FB40")
G1282O_0042FB40 *G1282O_0042FB40::F(G1282O_0042FB40 *src)
{
    G1282O_0042FB40 *p = src;
    vt0 = &PTR_FUN_00a856cc;
    a = p->a;
    if (a) a->AddRef();
    f8 = p->f8;
    fc = p->fc;
    f10 = p->f10;
    char *w = p ? (char *)p + 0x14 : 0;
    void *q = w ? w + 4 : 0;
    bb.Sub_004089b0(q, 0, -1, &src);
    vt = &PTR_FUN_00a80810;
    f24 = 0;
    f28 = p->f28;
    c = p->c;
    return this;
}
#pragma code_seg()




