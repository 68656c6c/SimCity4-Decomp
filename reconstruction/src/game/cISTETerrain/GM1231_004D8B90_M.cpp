#pragma code_seg(".text$004D8B90")
int __fastcall FUN_004d8b90_g(int arg1)
{
    *(unsigned int *)(arg1 + 0x10) = 0xffffffff;
    *(unsigned char *)(arg1 + 0x14) = 1;
    *(unsigned int *)(arg1 + 0x18) = 0x3f800000;
    *(unsigned int *)(arg1 + 0x1c) = 0x3f800000;
    *(unsigned int *)(arg1 + 0x20) = 3;
    *(unsigned int *)(arg1 + 0x34) = 0x42c80000;
    return arg1;
}
#pragma code_seg()




