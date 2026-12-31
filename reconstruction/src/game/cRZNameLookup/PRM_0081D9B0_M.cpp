void __fastcall FUN_0081d9b0(int *arg1);
void RZSTLFree(void *block);
extern unsigned char PTR_FUN_00a80810;

#pragma code_seg(".text$0081D9B0")
void __fastcall FUN_0081d9b0(int *arg1)
{
    int *pi1;
    int *pi2;
    pi2 = *(int **)*arg1;
    if (pi2 != (int *)*arg1)
    {
        do
        {
            pi1 = pi2;
            pi2 = (int *)*pi2;
            pi1[4] = (int)&PTR_FUN_00a80810;
            int * c_102 = pi1;
            int * c_101 = c_102;
            if (c_101[5] != 0)
            {
                RZSTLFree((void *)c_101[5]);
            }
            RZSTLFree(c_101);
        }
        while (pi2 != (int *)*arg1);
    }
    *(int *)*arg1 = *arg1;
    *(int *)(*arg1 + 4) = *arg1;
    return;
}
#pragma code_seg()
