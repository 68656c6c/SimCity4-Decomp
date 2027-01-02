#include <vector>
#include "cParseError.h"
struct FV { float *b, *e, *c; void Erase(float *, float *); void Ins(float *, const float *, const float *, unsigned, unsigned);
  void push_back(const float &x) { if (e != c) { if (e) { *e = x; } e++; } else { Ins(e, &x, &x, 1, 1); } } };
struct VU { unsigned *first, *last; };
struct Src { char *base; };
struct Obj { char pad_u1[0x360]; int flags; char pad_0x364[0x37c - 0x364]; FV v; char pad_0x388[0x3b0 - 0x388]; float f3b0; };
extern VU DAT_00b22d2c;
extern char DAT_00aa0228[], DAT_00aa0230[], DAT_00aa000c[];
int __cdecl FUN_0067a660(VU *, Src *, int);
char __cdecl FUN_0067a7d0(VU *, Src *, const char *, int);
float __cdecl ParseFloat_0067BBA0(char *);
#pragma code_seg(".text$00599CE0")
void __stdcall Parse_00599CE0(Src *s, Obj *o)
{
    float f;
    FUN_0067a660(&DAT_00b22d2c, s, 1);
    FV *v = &o->v;
    v->Erase(v->b, v->e);
    {
        unsigned i = 0;
        while (i < (unsigned)(DAT_00b22d2c.last - DAT_00b22d2c.first))
        {
            char * c_6 = s->base;
            float x = ParseFloat_0067BBA0(c_6 + DAT_00b22d2c.first[i] * 20);
            ((std::vector<float> *)v)->push_back(x);
            i++;
        }
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, s, DAT_00aa0228, 1))
    {
        char * a_27 = s->base + DAT_00b22d2c.first[0] * 20;
        f = ParseFloat_0067BBA0(a_27);
        if (f < 0.0f || f > 1.0f)
        {
            goto bad;
        }
        o->f3b0 = f;
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, s, DAT_00aa0230, 0))
    {
        o->flags |= 0x10;
    }
    return;
    bad:
    throw nSCRes::cParseError(DAT_00aa000c, 0.0, 1.0f, (double)f);
}
#pragma code_seg()
