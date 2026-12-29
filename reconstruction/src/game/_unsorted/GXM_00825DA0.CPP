typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int undefined4;
int __fastcall FUN_00825da0(int param_1, int _edx, byte param_2, byte param_3, byte param_4);

#pragma code_seg(".text$00825DA0")
int __fastcall FUN_00825da0(int param_1, int _edx, byte param_2, byte param_3, byte param_4)
{
    unsigned iVar1;
    iVar1 = 0;
    switch (*(undefined4 *)(param_1 + 0xc))
    {
        case 4:
        case 6:
        return (uint)(param_4 >> 3) + (((param_2 & 0xf8) + 0x100) * 0x20 + (param_3 & 0xf8)) * 4;
        case 5:
        return (uint)(param_4 >> 3) + ((param_2 & 0xf8) * 0x20 + (param_3 & 0xfc)) * 8;
        case 7:
        return ((param_2 & 0xf0) + 0xf00) * 0x10 + (param_3 & 0xf0) + (uint)(param_4 >> 4);
        case 8:
        case 9:
        iVar1 = ((param_2 + 0xff00) * 0x100 + (uint)param_3) * 0x100 + (uint)param_4;
    }
    return iVar1;
}
#pragma code_seg()
