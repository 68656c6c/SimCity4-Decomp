typedef long long longlong;
typedef int code();
typedef unsigned short wchar_t;

/* mac: cSC4LandfillDeveloper::Init (mac 000409b2, string) */
extern char G318a, G318b, G318c;
void __cdecl G318Free(int p);
struct G318T { void L(int a); };
#pragma code_seg(".text$006BDD10")
void __fastcall G318W(int *t)
{
    int *s = t + 0x23;
    t[0] = (int)&G318a;
    t[1] = (int)&G318b;
    t[2] = (int)&G318c;
    if (s[1]) {
        ((G318T *)s)->L(((int *)*s)[1]);
        ((int *)*s)[2] = *s;
        ((int *)*s)[1] = 0;
        ((int *)*s)[3] = *s;
        s[1] = 0;
    }
    if (*s) G318Free(*s);
    if (t[0x14]) G318Free(t[0x14]);
}




