typedef unsigned char byte;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_007fb340_007FB340_007FB340(int arg1, int _edx, char arg2, float arg3);

#pragma code_seg(".text$007FB340")
undefined4 __fastcall FUN_007fb340_007FB340_007FB340(int arg1, int _edx, char arg2, float arg3)
{
    if (arg2 != '\0')
    {
        if (arg3 == -100.0f)
        {
            return 2;
        }
        if (!(arg3 == -200.0f || arg3 > 0.99f))
        {
            *(byte *)(arg1 + 0x20) = *(byte *)(arg1 + 0x20) | 2;
            *(float *)(arg1 + 0x30) = arg3;
            return 2;
        }
    }
    *(byte *)(arg1 + 0x20) = *(byte *)(arg1 + 0x20) & 0xfd;
    *(undefined4 *)(arg1 + 0x30) = 0x3f800000;
    return 2;
}
#pragma code_seg()
