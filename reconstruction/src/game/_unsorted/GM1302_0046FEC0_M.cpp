//@@block 0046FEC0
typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_0046fec0(int arg1, int arg2, undefined4 *arg3);

#pragma code_seg(".text$0046FEC0")
void  FUN_0046fec0(int arg1, int arg2, undefined4 *arg3)
{
    int i1;
    int i2;
    i1 = (arg2 - arg1) / 0x14;
    if (i1 >= 4)
    {
        i2 = (i1 - 4U >> 2) + 1;
        i1 = i1 + i2 * -4;
        do
        {
            arg3[-5] = *(undefined4 *)(arg2 + -0x14);
            arg3[-4] = *(undefined4 *)(arg2 + -0x10);
            arg3[-3] = *(undefined4 *)(arg2 + -0xc);
            *(undefined1 *)(arg3 + -2) = *(undefined1 *)(arg2 + -8);
            arg3[-1] = *(undefined4 *)(arg2 + -4);
            arg3[-10] = *(undefined4 *)(arg2 + -0x28);
            arg3[-9] = *(undefined4 *)(arg2 + -0x24);
            arg3[-8] = *(undefined4 *)(arg2 + -0x20);
            *(undefined1 *)(arg3 + -7) = *(undefined1 *)(arg2 + -0x1c);
            arg3[-6] = *(undefined4 *)(arg2 + -0x18);
            arg3[-0xf] = *(undefined4 *)(arg2 + -0x3c);
            arg3[-0xe] = *(undefined4 *)(arg2 + -0x38);
            arg3[-0xd] = *(undefined4 *)(arg2 + -0x34);
            *(undefined1 *)(arg3 + -0xc) = *(undefined1 *)(arg2 + -0x30);
            arg3[-0xb] = *(undefined4 *)(arg2 + -0x2c);
            arg3[-0x14] = *(undefined4 *)(arg2 + -0x50);
            arg3[-0x13] = *(undefined4 *)(arg2 + -0x4c);
            arg3[-0x12] = *(undefined4 *)(arg2 + -0x48);
            *(undefined1 *)(arg3 + -0x11) = *(undefined1 *)(arg2 + -0x44);
            arg3[-0x10] = *(undefined4 *)(arg2 + -0x40);
            arg2 = arg2 + -0x50;
            arg3 = arg3 + -0x14;
            i2 = i2 + -1;
        }
        while (i2 != 0);
    }
    if (0 < i1)
    {
        do
        {
            arg2 = arg2 + -0x14;
            arg3 = arg3 + -5;
            i1 = i1 + -1;
            arg3[0] = *(undefined4 *)(arg2);
            arg3[1] = *(undefined4 *)(arg2 + 4);
            arg3[2] = *(undefined4 *)(arg2 + 8);
            *(undefined1 *)(arg3 + 3) = *(undefined1 *)(arg2 + 0xc);
            arg3[4] = *(undefined4 *)(arg2 + 0x10);
        }
        while (i1 != 0);
    }
    return;
}
#pragma code_seg()




