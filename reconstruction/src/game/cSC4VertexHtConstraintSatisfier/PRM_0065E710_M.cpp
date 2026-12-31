unsigned char __fastcall FUN_0065e710(int arg1, int _edx, unsigned int arg2, unsigned int arg3);

#pragma code_seg(".text$0065E710")
unsigned char __fastcall FUN_0065e710(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
    if (*(char *)(arg1 + 4) != '\0')
    {
        return 0;
    }
    *(unsigned char *)(arg1 + 4) = 1;
    *(unsigned char *)(arg1 + 5) = 1;
    *(unsigned int *)(arg1 + 8) = arg2;
    *(unsigned int *)(arg1 + 0xc) = arg3;
    return 1;
}
#pragma code_seg()
