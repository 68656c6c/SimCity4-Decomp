#include <vector>
#include "cParseError.h"
typedef unsigned int uint;
struct FV { float *b, *e, *c; char Erase(float *, float *); void Ins(float *, float *, float *, unsigned, unsigned); };
struct VU { unsigned *first, *last; };
struct Src { char *base; };
struct Obj { char pad_u1[0x160]; float f160; float f164; char pad_0x168[0x1b4 - 0x168]; FV v; };
extern VU DAT_00b22d2c;
extern char DAT_00aa0228[], DAT_00aa0220[], DAT_00aa000c[];
int __cdecl FUN_0067a660(VU *, Src *, int);
char __cdecl FUN_0067a7d0(VU *, Src *, const char *, int);
float __cdecl ParseFloat_0067BBA0(char *);
#pragma code_seg(".text$00599B60")
void __stdcall Parse_00599B60(Src *s, Obj *o)
{
    FUN_0067a660(&DAT_00b22d2c, s, 1);
    FV *v = &o->v;
    v->Erase(v->b, v->e);
    FV c_27 = o->v;
    unsigned i = 0;
    if (i < (unsigned)(DAT_00b22d2c.last - DAT_00b22d2c.first))
    {
        do
        {
            char * c_49 = *(char * *)&s->base;
            float x = ParseFloat_0067BBA0(c_49 + DAT_00b22d2c.first[i] * 20);
            ((std::vector<float>*)v)->push_back(x);
            i++;
        }
        while (i < (unsigned)(DAT_00b22d2c.last - DAT_00b22d2c.first));
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, s, DAT_00aa0228, 1))
    {
        char * a_224 = s->base + DAT_00b22d2c.first[0] * 20;
        float f = ParseFloat_0067BBA0(a_224);
        if (f < 0.0f || f > 1.0f)
        {
            throw nSCRes::cParseError(DAT_00aa000c, 0.0f, 1.0f, (double)f);
        }
        o->f160 = f;
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, s, DAT_00aa0220, 1))
    {
        char * c_13 = s->base;
        o->f164 = ParseFloat_0067BBA0(c_13 + DAT_00b22d2c.first[0] * 20);
    }
}
#pragma code_seg()
