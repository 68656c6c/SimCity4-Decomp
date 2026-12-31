typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void  FUN_007cf6b0(int param_1, int param_2);
void __fastcall FUN_007d0630(int *param_1);
uint FUN_0090cf63();

/* mac: cSC4ConfigRuleManager::ApplyOptionGroupSetting (mac 0050f9ae, vtable) */
#pragma code_seg(".text$007D0630")
void __fastcall FUN_007d0630(int *param_1)
{
    unsigned int uStack_4;
    unsigned int c_13 = uStack_4;
    c_13 = param_1;
    if (param_1[0x1c] != 0)
    {
        FUN_0090cf63(param_1[0x1c]);
    }
    if (param_1[0x19] != 0)
    {
        FUN_0090cf63(param_1[0x19]);
    }
    if (param_1[0x16] != 0)
    {
        FUN_0090cf63(param_1[0x16]);
    }
    if (param_1[0x13] != 0)
    {
        FUN_0090cf63(param_1[0x13]);
    }
    if (param_1[0x10] != 0)
    {
        FUN_0090cf63(param_1[0x10]);
    }
    if (param_1[0xd] != 0)
    {
        FUN_0090cf63(param_1[0xd]);
    }
    ((uint (*)())FUN_007cf6b0)(param_1[10],param_1[0xb],(int)&uStack_4 + 3);
    if (param_1[10] != 0)
    {
        FUN_0090cf63(param_1[10]);
    }
    ((uint (*)())FUN_007cf6b0)(param_1[7],param_1[8],(int)&uStack_4 + 3);
    if (param_1[7] != 0)
    {
        FUN_0090cf63(param_1[7]);
    }
    if (*param_1 != 0)
    {
        FUN_0090cf63(*param_1);
    }
    return;
}
#pragma code_seg()
