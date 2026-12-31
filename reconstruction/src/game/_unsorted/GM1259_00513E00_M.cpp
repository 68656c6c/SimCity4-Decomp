typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4TrailerVehicle::SetAutomataGroup (mac 00391d80, fp) */

struct G1259V_513E { virtual void a(); virtual void b(); virtual void Rel(); };
void __cdecl G1259Free_513E(int p);
struct G1259T_513E { void L(int a); };
struct G1259R_513E { G1259V_513E *p; ~G1259R_513E() { if (p) p->Rel(); } };
struct G1259S_513E { int vt; G1259R_513E v; int s0; int s1; void D(); };
#pragma code_seg(".text$00513E00")
void G1259S_513E::D()
{
    int *s = &s0;
    if (s[1]) {
        ((G1259T_513E *)s)->L(((int *)*s)[1]);
        ((int *)*s)[2] = *s;
        ((int *)*s)[1] = 0;
        ((int *)*s)[3] = *s;
        s[1] = 0;
    }
    if (*s) G1259Free_513E(*s);
    v.G1259R_513E::~G1259R_513E();
}
#pragma code_seg()



