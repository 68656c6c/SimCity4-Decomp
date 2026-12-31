typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
int * __fastcall FUN_00572360(int *self, int _edx, int *param_2);
uint FUN_00570d10();
uint FUN_0090cf54();

#pragma code_seg(".text$00572360")
int * __fastcall FUN_00572360(int *self, int _edx, int *param_2)
{
    int *piVar1;
    int iVar2;
    int iVar3;
    iVar3 = (param_2[1] - *param_2) / 0x3c;
    iVar2 = 0;
    piVar1 = param_2;
    *self = 0;
    self[1] = 0;
    self[2] = 0;
    if (iVar3 != 0)
    {
        iVar2 = FUN_0090cf54(iVar3 * 0x3c);
    }
    *self = iVar2;
    self[1] = iVar2;
    self[2] = iVar3 * 0x3c + iVar2;
    iVar3 = FUN_00570d10(*piVar1,piVar1[1],iVar2,&param_2);
    self[1] = iVar3;
    return self;
}
#pragma code_seg()
