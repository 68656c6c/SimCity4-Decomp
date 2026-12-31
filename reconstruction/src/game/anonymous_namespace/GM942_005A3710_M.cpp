typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define in(x) 0
void __fastcall FUN_005a2960(int arg1, int _edx, unsigned char arg2, unsigned int *arg3);
void  FUN_005a3710(int *arg1, int arg2);
uint FUN_00408a70(...);
uint FUN_00580f10(...);
uint FUN_005e55e0(...);
uint FUN_0067a250(...);
uint FUN_0067a660(...);
uint FUN_0067a7d0(...);


#pragma intrinsic(memcmp)
extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
struct B2B0 { int x; };
struct B2Str { char *b, *e, *c; void FUN_00408a70(char *, char *, void *); };
struct B2Ent : B2B0, B2Str { int y; };
struct B2Args { B2Ent *begin; };
struct B2Idx { int *p; };
struct B2Desc {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void AddRef(); virtual void Release();
    int a4, a8;
    B2Str name;
    char grp;
    B2Desc *FUN_00580f10();
};
struct B2Parser { char unknown_0x00[0x430]; B2Ent cur; void FUN_005a2960(B2Args *, B2Desc *, int); };
struct B2Err { char d[0x1c]; };
extern B2Idx B2_g22d2c;
extern char B2_t24f4;
void FUN_0067a250(B2Err *, const char *);
__declspec(noreturn) void __stdcall FUN_009ef84f(void *, void *);
void FUN_0067a660(B2Idx *, B2Args *, int);
char FUN_0067a7d0(B2Idx *, B2Args *, const char *, int);
void *FUN_005e55e0(int);
#pragma code_seg(".text$005A3710")
void __stdcall FUN_005a3710(B2Args *args, B2Parser *parser)
{
    B2Str *cur = &parser->cur;
    if (cur->e - cur->b == 0 && memcmp(cur->b, "", 0) == 0)
    {
        B2Err err;
        FUN_0067a250(&err, "Not in effects block");
        FUN_009ef84f(&err, &B2_t24f4);
    }
    FUN_0067a660(&B2_g22d2c, args, 0);
    void *mem = FUN_005e55e0(0x1c);
    B2Desc *d = mem ? ((B2Desc *)mem)->FUN_00580f10() : 0;
    if (d) d->AddRef();
    if (FUN_0067a7d0(&B2_g22d2c, args, "name", 1))
    {
        B2Str *s = &args->begin[*B2_g22d2c.p];
        if (s != &d->name) { char t; d->name.FUN_00408a70(s->b, s->e, &t); }
    }
    else if (FUN_0067a7d0(&B2_g22d2c, args, "group", 1))
    {
        B2Str *s = &args->begin[*B2_g22d2c.p];
        if (s != &d->name) { char t; d->name.FUN_00408a70(s->b, s->e, &t); }
        d->grp = 1;
    }
    else
    {
        B2Err err;
        FUN_0067a250(&err, "Need at least -name or -group for anonymous attractor effect");
        FUN_009ef84f(&err, &B2_t24f4);
    }
    parser->FUN_005a2960(args, d, 1);
    if (d) d->Release();
}
#pragma code_seg()







