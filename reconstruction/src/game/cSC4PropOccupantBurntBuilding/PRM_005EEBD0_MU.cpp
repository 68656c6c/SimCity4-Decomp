void __fastcall FUN_005eebd0_005EEBD0(int arg1, int _edx, unsigned int *arg2);

#pragma code_seg(".text$005EEBD0")
void __fastcall FUN_005eebd0_005EEBD0(int arg1, int _edx, unsigned int *arg2)
{
    unsigned int *pu1;
    unsigned int c_44 = arg1;
    if ((*(int **)(c_44 + -0x40) != *(int **)(c_44 + -0x3c)))
    {
        if ((pu1 = (unsigned int *)**(int **)(arg1 + -0x40), pu1 != (unsigned int *)0x0))
        {
            *arg2 = *(unsigned int *)*pu1;
            return;
        }
    }
    *arg2 = 0;
    return;
}
#pragma code_seg()
