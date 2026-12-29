int * __fastcall FUN_00462670(int *arg1, int _edx, int arg2, int arg3);
int FUN_0090cf54(...);

#pragma code_seg(".text$00462670")
int * __fastcall FUN_00462670(int *arg1, int _edx, int arg2, int arg3)
{
    int i1;
    i1 = 0;
    *arg1 = 0;
    int * c_368 = arg1;
    int * c_16 = c_368;
    c_16[1] = 0;
    c_16[2] = 0;
    if (arg2 != 0)
    {
        i1 = FUN_0090cf54(arg2 * 2);
    }
    int * c_10 = c_16;
    c_10[2] = i1 + arg2 * 2;
    *c_10 = i1;
    c_10[1] = i1;
    return c_10;
}
#pragma code_seg()

