void  FUN_0053d600(int arg1, int arg2, unsigned int *arg3);

#pragma code_seg(".text$0053D600")
void  FUN_0053d600(int arg1, int arg2, unsigned int *arg3)
{
    int i1;
    unsigned int *pu2;
    int i3;
    long i4;
    i4 = (arg1 - arg2) / 0xc;
    if (i4 >= 4)
    {
        i3 = (i4 - 4U >> 2) + 1;
        i4 = i4 + i3 * -4;
        do
        {
            i1 = arg1 - 0xc;
            *arg3 = *(unsigned int *)(arg1 + -0xc);
            arg3[1] = *(unsigned int *)(arg1 + -8);
            arg3[2] = *(unsigned int *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[3] = *(unsigned int *)(arg1 + -0xc);
            arg3[4] = *(unsigned int *)(arg1 + -8);
            arg3[5] = *(unsigned int *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[6] = *(unsigned int *)(arg1 + -0xc);
            arg3[7] = *(unsigned int *)(arg1 + -8);
            arg3[8] = *(unsigned int *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[9] = *(unsigned int *)(arg1 + -0xc);
            arg3[10] = *(unsigned int *)(arg1 + -8);
            arg3[0xb] = *(unsigned int *)(arg1 + -4);
            arg1 = i1;
            arg3 = arg3 + 0xc;
        }
        while (--i3 != 0);
    }
    if (0 < i4)
    {
        pu2 = (unsigned int *)(arg1 + -4);
        do
        {
            *arg3 = pu2[-2];
            arg3[1] = pu2[-1];
            arg3[2] = *pu2;
            pu2 = pu2 + -3;
            arg3 = arg3 + 3;
            i4 = i4 + -1;
        }
        while (i4 != 0);
    }
    return;
}
#pragma code_seg()





