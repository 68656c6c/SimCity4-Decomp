//@@block 00586E30
int *  FUN_00586e30(int arg1, int *arg2, int *arg3);

struct RC586 { void AddRef(); void Release(); };
#pragma code_seg(".text$00586E30")
int *  FUN_00586e30(int arg1, int *arg2, int *arg3)
{
    int i1;
    int i2;
    int *pi3;
    i2 = (int)arg2 - arg1 >> 2;
    pi3 = arg2;
    if (i2 > 0)
    {
        arg2 = (int *)i2;
        do
        {
            pi3 = pi3 + -1;
            arg3 = arg3 + -1;
            if (pi3 != arg3)
            {
                i2 = *pi3;
                i1 = *arg3;
                if (i2 != i1)
                {
                    if (i2 != 0)
                    {
                        ((RC586*)i2)->AddRef();
                    }
                    *arg3 = i2;
                    if (i1 != 0)
                    {
                        ((RC586*)i1)->Release();
                    }
                }
            }
            arg2 = (int *)((int)arg2 + -1);
        }
        while (arg2 != (int *)0x0);
        return arg3;
    }
    else
    {
        return arg3;
    }
}
#pragma code_seg()




