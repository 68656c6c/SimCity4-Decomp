//@@block 006193D0
void __fastcall FUN_006193d0(int arg1, int _edx, float *arg2);

#pragma code_seg(".text$006193D0")
void __fastcall FUN_006193d0(int arg1, int _edx, float *arg2)
{
    arg2[2] = 0.0;
    *arg2 = 0.0;
    arg2[1] = -3.4028235e+38;
    *arg2 = *(float *)(arg1 + 0x9c);
    arg2[2] = *(float *)(arg1 + 0xa4);
    if (*(float *)(arg1 + 0xa0) > -3.4028235e+38f)
    {
        arg2[1] = *(float *)(arg1 + 0xa0);
    }
    *arg2 = *(float *)(arg1 + 0xb4) + *arg2;
    arg2[2] = *(float *)(arg1 + 0xbc) + arg2[2];
    if (*(float *)(arg1 + 0xb8) > arg2[1])
    {
        arg2[1] = *(float *)(arg1 + 0xb8);
    }
    *arg2 = *(float *)(arg1 + 0xcc) + *arg2;
    arg2[2] = *(float *)(arg1 + 0xd4) + arg2[2];
    if (*(float *)(arg1 + 0xd0) > arg2[1])
    {
        arg2[1] = *(float *)(arg1 + 0xd0);
    }
    *arg2 = *(float *)(arg1 + 0xe4) + *arg2;
    arg2[2] = *(float *)(arg1 + 0xec) + arg2[2];
    if (*(float *)(arg1 + 0xe8) > arg2[1])
    {
        arg2[1] = *(float *)(arg1 + 0xe8);
    }
    *arg2 = *arg2 * 0.25f;
    arg2[2] = arg2[2] * 0.25f;
    return;
}
#pragma code_seg()



