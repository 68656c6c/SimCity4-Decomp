#include <vector>
#include "cParseError.h"
struct FV { float *b, *e, *c; void Erase(float *, float *); void Ins(float *, float *, float *, unsigned, unsigned); };
struct VU { unsigned *first, *last; };
struct Src { char *base; };
struct Obj { char pad_u1[0x370]; FV v; char pad_0x37c[0x3b4 - 0x37c]; float f3b4; };
extern VU DAT_00b22d2c;
extern char DAT_00aa0228[], DAT_00aa000c[];
int __cdecl FUN_0067a660(VU *, Src *, int);
char __cdecl FUN_0067a7d0(VU *, Src *, const char *, int);
float __cdecl ParseFloat_0067BBA0(char *);
#pragma code_seg(".text$00599F10")
void __stdcall FUN_00599f10(Src *s, Obj *o)
{
    FUN_0067a660(&DAT_00b22d2c, s, 1);
    FV *v = &o->v;
    v->Erase(v->b, v->e);
    for (unsigned i = 0; i < (unsigned)(DAT_00b22d2c.last - DAT_00b22d2c.first); i++)
    {
        char * c_2 = s->base;
        float x = ParseFloat_0067BBA0(c_2 + DAT_00b22d2c.first[i] * 20);
        ((std::vector<float> *)v)->push_back(x);
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, s, DAT_00aa0228, 1))
    {
        char * a_23 = s->base + DAT_00b22d2c.first[0] * 20;
        float f = ParseFloat_0067BBA0(a_23);
        if (f < 0.0f || f > 1.0f)
        {
            throw nSCRes::cParseError(DAT_00aa000c, 0.0, 1.0, (double)f);
        }
        else
        {
            o->f3b4 = f;
        }
    }
}
#pragma code_seg()
