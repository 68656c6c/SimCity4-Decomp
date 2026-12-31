#include "cParseError.h"
struct G219V_007E4250 { char *base; int a; int b; };
struct G219L_007E4250 { int *p; int a; int b; };
struct G219S_007E4250 { char unknown_0x00[0x90]; char *arr; char pad_0x94[0xa0 - 0x94]; int *cnt; char pad_0xa4[0xbc - 0xa4]; int q; };
extern char DAT_00a9fcd8[];
void __cdecl G219a_0067A660(G219L_007E4250 *out, G219V_007E4250 *v, int n);
unsigned char __cdecl G219c_007E4050(int q, char *a, char *b, char *c);
void RZSTLFree(void *block);
struct G219T_007E4250 { void Do(G219V_007E4250 *v, G219S_007E4250 *s); };
#pragma code_seg(".text$007E4250")
void G219T_007E4250::Do(G219V_007E4250 *v, G219S_007E4250 *s)
{
    G219L_007E4250 L;
    L.p = 0; L.a = 0; L.b = 0;
    G219a_0067A660(&L, v, 2);
    char *b0 = v->base + L.p[0] * 0x14; char *b1 = v->base + L.p[1] * 0x14;
    int *cnt = s->cnt; char *arr = s->arr; int q = s->q;
    if (!G219c_007E4050(q, arr + cnt[-1] * 0x7c + 0x4c, b0, b1)) {
        throw nSCRes::cParseError(DAT_00a9fcd8);
    }
    if (L.p) RZSTLFree(L.p);
}
#pragma code_seg()
