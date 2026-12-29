//@@block 0053D600
typedef unsigned int undefined4;
void  FUN_0053d600(int arg1, int arg2, undefined4 *arg3);

#pragma code_seg(".text$0053D600")
void  FUN_0053d600(int arg1, int arg2, undefined4 *arg3)
{
    int i1;
    undefined4 *pu2;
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
            *arg3 = *(undefined4 *)(arg1 + -0xc);
            arg3[1] = *(undefined4 *)(arg1 + -8);
            arg3[2] = *(undefined4 *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[3] = *(undefined4 *)(arg1 + -0xc);
            arg3[4] = *(undefined4 *)(arg1 + -8);
            arg3[5] = *(undefined4 *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[6] = *(undefined4 *)(arg1 + -0xc);
            arg3[7] = *(undefined4 *)(arg1 + -8);
            arg3[8] = *(undefined4 *)(arg1 + -4);
            arg1 = i1;
            i1 = arg1 - 0xc;
            arg3[9] = *(undefined4 *)(arg1 + -0xc);
            arg3[10] = *(undefined4 *)(arg1 + -8);
            arg3[0xb] = *(undefined4 *)(arg1 + -4);
            arg1 = i1;
            arg3 = arg3 + 0xc;
        }
        while (--i3 != 0);
    }
    if (0 < i4)
    {
        pu2 = (undefined4 *)(arg1 + -4);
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





