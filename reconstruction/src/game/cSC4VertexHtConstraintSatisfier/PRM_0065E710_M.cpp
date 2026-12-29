typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined1 __fastcall FUN_0065e710(int arg1, int _edx, undefined4 arg2, undefined4 arg3);

#pragma code_seg(".text$0065E710")
undefined1 __fastcall FUN_0065e710(int arg1, int _edx, undefined4 arg2, undefined4 arg3)
{
    if (*(char *)(arg1 + 4) != '\0')
    {
        return 0;
    }
    *(undefined1 *)(arg1 + 4) = 1;
    *(undefined1 *)(arg1 + 5) = 1;
    *(undefined4 *)(arg1 + 8) = arg2;
    *(undefined4 *)(arg1 + 0xc) = arg3;
    return 1;
}
#pragma code_seg()
