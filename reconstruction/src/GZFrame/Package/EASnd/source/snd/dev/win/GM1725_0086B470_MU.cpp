// flags: vc6pp
typedef void (__cdecl *PF)(int);
extern PF DAT_00b508fc_0086B470;
void __cdecl FUN_0086b400_0086B470(int);
#pragma code_seg(".text$0086B470")
int __cdecl SNDPLATFORM_fxinit(int unused, int a)
{
    DAT_00b508fc_0086B470 = FUN_0086b400_0086B470;
    FUN_0086b400_0086B470(a);
    return 0;
}
#pragma code_seg()
