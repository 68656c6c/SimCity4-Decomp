// flags: vc6pp
struct Sn79_0086DC00;
struct Tb79_0086DC00 { int f0; Sn79_0086DC00 *f4; };
struct Sn79_0086DC00 { char p[0x9c]; int f9c; };
Tb79_0086DC00 *__cdecl A79_0086AB60_0086DC00(int h);
void __cdecl B79_0086AB30_0086DC00(int h);
int __cdecl C79_0086A900_0086DC00(Sn79_0086DC00 *v);
#pragma code_seg(".text$0086DC00")
int __cdecl SNDPLATFORM_removetimbre(Sn79_0086DC00 *s)
{
    Tb79_0086DC00 *t = A79_0086AB60_0086DC00(s->f9c);
    if (!t || !t->f4) return 0;
    B79_0086AB30_0086DC00(s->f9c);
    return C79_0086A900_0086DC00(t->f4);
}
#pragma code_seg()
// submitted: trial-user
