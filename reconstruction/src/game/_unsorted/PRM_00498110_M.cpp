void __fastcall FUN_00498110(int *arg1);
void RZSTLFree(void *block);
extern unsigned char PTR_FUN_00a80810;

#pragma code_seg(".text$00498110")
void __fastcall FUN_00498110(int *arg1)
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
            pi1[7] = (int)&PTR_FUN_00a80810;
            int * c_103 = pi1;
            int * c_102 = c_103;
            if (c_102[8] != 0)
            {
                RZSTLFree((void *)c_102[8]);
            }
            RZSTLFree(c_102);
        }
        while (pi2 != (int *)*arg1);
    }
    *(int *)*arg1 = *arg1;
    *(int *)(*arg1 + 4) = *arg1;
    return;
}
#pragma code_seg()
