//@@block 00812970
typedef unsigned char undefined;
void __fastcall FUN_00812970(int *arg1);
int FUN_0090cf63(...);
extern undefined PTR_FUN_00a80810;

#pragma code_seg(".text$00812970")
void __fastcall FUN_00812970(int *arg1)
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
            pi1[2] = (int)&PTR_FUN_00a80810;
            int * c_391 = pi1;
            int * c_3 = c_391;
            if (c_3[3] != 0)
            {
                FUN_0090cf63(c_391[3]);
            }
            FUN_0090cf63(c_391);
        }
        while (pi2 != (int *)*arg1);
    }
    *(int *)*arg1 = *arg1;
    *(int *)(*arg1 + 4) = *arg1;
    return;
}
#pragma code_seg()
