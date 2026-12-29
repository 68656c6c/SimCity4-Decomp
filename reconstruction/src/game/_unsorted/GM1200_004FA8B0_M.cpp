//@@block 004FA8B0
typedef unsigned int undefined4;
void  FUN_004fa8b0(int arg1, int arg2, undefined4 *arg3);

#pragma code_seg(".text$004FA8B0")
void  FUN_004fa8b0(int arg1, int arg2, undefined4 *arg3)
{
    int i1;
    int i2;
    i2 = (arg2 - arg1) / 0xc;
    if (i2 >= 4)
    {
        i1 = (i2 - 4U >> 2) + 1;
        i2 = i2 + i1 * -4;
        do
        {
            arg3[-3] = *(undefined4 *)(arg2 + -0xc);
            arg3[-2] = *(undefined4 *)(arg2 + -8);
            arg3[-1] = *(undefined4 *)(arg2 + -4);
            arg3[-6] = *(undefined4 *)(arg2 + -0x18);
            arg3[-5] = *(undefined4 *)(arg2 + -0x14);
            arg3[-4] = *(undefined4 *)(arg2 + -0x10);
            arg3[-9] = *(undefined4 *)(arg2 + -0x24);
            arg3[-8] = *(undefined4 *)(arg2 + -0x20);
            arg3[-7] = *(undefined4 *)(arg2 + -0x1c);
            arg3[-0xc] = *(undefined4 *)(arg2 + -0x30);
            arg3[-0xb] = *(undefined4 *)(arg2 + -0x2c);
            arg3[-10] = *(undefined4 *)(arg2 + -0x28);
            arg2 = arg2 + -0x30;
            arg3 = arg3 + -0xc;
            i1 = i1 + -1;
        }
        while (0 != i1);
    }
    if (0 < i2)
    {
        do
        {
            arg2 = arg2 + -0xc;
            arg3 = arg3 + -3;
            i2 = i2 + -1;
            arg3[0] = *(undefined4 *)(arg2);
            arg3[1] = *(undefined4 *)(arg2 + 4);
            arg3[2] = *(undefined4 *)(arg2 + 8);
        }
        while (i2 != 0);
    }
    return;
}
#pragma code_seg()




