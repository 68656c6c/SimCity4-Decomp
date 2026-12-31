typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_0050bcb0(unsigned int *self, int _edx, int *param_2);
uint FUN_0090cf54();

#pragma code_seg(".text$0050BCB0")
unsigned int * __fastcall FUN_0050bcb0(unsigned int *self, int _edx, int *param_2)
{
    unsigned int *puVar1;
    unsigned iVar2;
    unsigned int *puVar3;
    unsigned int *puVar4;
    iVar2 = (param_2[1] - *param_2) / 0xc;
    *self = 0;
    self[1] = 0;
    self[2] = 0;
    if (iVar2 != 0)
    {
        puVar3 = (unsigned int *)FUN_0090cf54(iVar2 * 0xc);
    }
    else
    {
        puVar3 = (unsigned int *)0x0;
    }
    *self = puVar3;
    self[1] = puVar3;
    self[2] = puVar3 + iVar2 * 3;
    puVar1 = (unsigned int *)param_2[1];
    for (puVar4 = (unsigned int *)*param_2; puVar4 != puVar1; puVar4 = puVar4 + 3)
    {
        if (puVar3 != (unsigned int *)0x0)
        {
            *puVar3 = *puVar4;
            puVar3[1] = puVar4[1];
            puVar3[2] = puVar4[2];
        }
        puVar3 = puVar3 + 3;
    }
    self[1] = puVar3;
    return self;
}
#pragma code_seg()
