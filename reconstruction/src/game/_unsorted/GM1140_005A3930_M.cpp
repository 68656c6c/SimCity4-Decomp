#pragma intrinsic(memcmp)
extern "C" int memcmp(const void*,const void*,unsigned);
struct ArgV { char s[20]; };
struct Args { ArgV* b; };
struct PErr { char s[0x1c]; };
struct Desc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void AddRef(); virtual void Release(); int p4[2]; int mc; char m10; char pad_0x11[3]; float m14; };
struct DescRaw { Desc* Ctor(); };
struct Parser { char pad_u1[0x430]; void Add(Args*,Desc*,int); };
extern unsigned* DAT_00b22d2c;
extern char DAT_00a80bf0[];
extern char DAT_00b024f4[];
extern "C" void FUN_0067a250(PErr*,const char*,...);
extern "C" __declspec(noreturn) void __stdcall FUN_009ef84f(void*,void*);
extern "C" void FUN_0067a660(unsigned**,Args*,int);
extern "C" char FUN_0067a7d0(unsigned**,Args*,const char*,int);
extern "C" float ParseFloat_0067BBA0(ArgV*);
extern "C" int ParseInt_0067BC00(ArgV*);
#pragma code_seg(".text$005A3930")
void __stdcall FUN_005a3930(Args* a, Parser* ps)
{
    PErr err;
    Desc* d;
    void* mem;
    long v;
    int* s = ((char*)ps + 0x430) ? (int*)((char*)ps + 0x434) : 0;
    char* sb = (char*)s[0];
    if ((unsigned)(s[1] - s[0]) == 0 && memcmp(sb, DAT_00a80bf0, s[1] - s[0]) == 0)
    {
        FUN_0067a250(&err, "Not in effects block");
        FUN_009ef84f(&err, DAT_00b024f4);
    }
    FUN_0067a660(&DAT_00b22d2c, a, 0);
    mem = operator new(0x18);
    d = mem ? ((DescRaw*)mem)->Ctor() : 0;
    if (d)
    {
        d->AddRef();
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, a, "slave", 0))
    {
        d->mc |= 8;
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, a, "target", 0))
    {
        d->mc |= 4;
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, a, "attachRadius", 1))
    {
        ArgV* c_41 = a->b;
        d->m14 = ParseFloat_0067BBA0(&(c_41)[*DAT_00b22d2c]);
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, a, "zoom", 1))
    {
        ArgV* a_27 = &a->b[*DAT_00b22d2c];
        v = ParseInt_0067BC00(a_27);
        if (v < 1 || v > 5)
        {
            goto bad1;
        }
        d->m10 = (char)v - 1;
        d->mc |= 1;
    }
    if (FUN_0067a7d0(&DAT_00b22d2c, a, "rotation", 1))
    {
        ArgV* a_34 = &a->b[*DAT_00b22d2c];
        v = ParseInt_0067BC00(a_34);
        if (v < 0 || v > 3)
        {
            goto bad2;
        }
        d->m10 = (char)v;
        d->mc |= 2;
    }
    ps->Add(a, d, 1);
    if (d)
    {
        d->Release();
    }
    return;
    bad1:
    FUN_0067a250(&err, "argument out of range: expecting [%d..%d], got %d", 1, 5, v);
    FUN_009ef84f(&err, DAT_00b024f4);
    bad2:
    FUN_0067a250(&err, "argument out of range: expecting [%d..%d], got %d", 0, 3, v);
    FUN_009ef84f(&err, DAT_00b024f4);
}
#pragma code_seg()







