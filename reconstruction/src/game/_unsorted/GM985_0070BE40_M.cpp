//@@block 0070BE40
typedef unsigned int undefined4;
int FUN_007075c0(...);
int FUN_0090cf63(...);

#pragma code_seg(".text$0070BE40")
struct T70be40 { void F(int arg1); };
struct L70be40 { int p; void FUN_007075c0(); };
void T70be40::F(int arg1)
{
    int *pi1;
    int i2;
    int *pi3;
    while (arg1 != 0)
    {
        F(*(undefined4 *)(arg1 + 0xc));
        pi1 = *(int **)(arg1 + 0x90);
        i2 = *(int *)(arg1 + 8);
        for (pi3 = *(int **)(arg1 + 0x8c); pi3 != pi1; pi3 = pi3 + 3)
        {
            if (*pi3 != 0)
            {
                FUN_0090cf63(*pi3);
            }
        }
        if (*(int *)(arg1 + 0x8c) != 0)
        {
            FUN_0090cf63(*(int *)(arg1 + 0x8c));
        }
        {
            L70be40 *l = (L70be40 *)(arg1 + 0x88);
            l->FUN_007075c0();
            if (l->p != 0)
            {
                FUN_0090cf63(l->p);
            }
        }
        pi1 = *(int **)(arg1 + 0x50);
        for (pi3 = *(int **)(arg1 + 0x4c); pi3 != pi1; pi3 = pi3 + 3)
        {
            if (*pi3 != 0)
            {
                FUN_0090cf63(*pi3);
            }
        }
        if (*(int *)(arg1 + 0x4c) != 0)
        {
            FUN_0090cf63(*(int *)(arg1 + 0x4c));
        }
        {
            L70be40 *l = (L70be40 *)(arg1 + 0x48);
            l->FUN_007075c0();
            if (l->p != 0)
            {
                FUN_0090cf63(l->p);
            }
        }
        FUN_0090cf63(arg1);
        arg1 = i2;
    }
    return;
}
#pragma code_seg()





