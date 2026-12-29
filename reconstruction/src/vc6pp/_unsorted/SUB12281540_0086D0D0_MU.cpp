// flags: vc6pp
typedef struct S { unsigned char n; char pad[3]; short v[1]; } S;
void __cdecl FUN_0086be20_0086D0D0(int);
#pragma code_seg(".text$0086D0D0")
int __cdecl SFILTER_a_0086D0D0(S *p)
{
int i; for (i = 0; i < p->n; i++) FUN_0086be20_0086D0D0(p->v[i]); return 0;
}
#pragma code_seg()
