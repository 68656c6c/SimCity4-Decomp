typedef long long longlong;
typedef int code();
typedef unsigned short wchar_t;

/* mac: SL::OnView3DInit (mac 0002a0e0, calls) */
struct G318V { virtual void a(); virtual void b(); virtual void Rel(); };
extern char G318a_6039;
void __cdecl G318Free(int p);
struct G318T_6039 { void L(int a); };
#pragma code_seg(".text$006039C0")
void __fastcall G318W_6039(int *t)
{
    int *s = t + 4;
    t[0] = (int)&G318a_6039;
    if (s[1]) {
        ((G318T_6039 *)s)->L(((int *)*s)[1]);
        ((int *)*s)[2] = *s;
        ((int *)*s)[1] = 0;
        ((int *)*s)[3] = *s;
        s[1] = 0;
    }
    if (*s) G318Free(*s);
    if (t[3]) ((G318V *)t[3])->Rel();
}




