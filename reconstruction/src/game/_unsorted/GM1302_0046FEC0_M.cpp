void  FUN_0046fec0(int arg1, int arg2, unsigned int *arg3);

#pragma code_seg(".text$0046FEC0")
void  FUN_0046fec0(int arg1, int arg2, unsigned int *arg3)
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
            arg3[-5] = *(unsigned int *)(arg2 + -0x14);
            arg3[-4] = *(unsigned int *)(arg2 + -0x10);
            arg3[-3] = *(unsigned int *)(arg2 + -0xc);
            *(unsigned char *)(arg3 + -2) = *(unsigned char *)(arg2 + -8);
            arg3[-1] = *(unsigned int *)(arg2 + -4);
            arg3[-10] = *(unsigned int *)(arg2 + -0x28);
            arg3[-9] = *(unsigned int *)(arg2 + -0x24);
            arg3[-8] = *(unsigned int *)(arg2 + -0x20);
            *(unsigned char *)(arg3 + -7) = *(unsigned char *)(arg2 + -0x1c);
            arg3[-6] = *(unsigned int *)(arg2 + -0x18);
            arg3[-0xf] = *(unsigned int *)(arg2 + -0x3c);
            arg3[-0xe] = *(unsigned int *)(arg2 + -0x38);
            arg3[-0xd] = *(unsigned int *)(arg2 + -0x34);
            *(unsigned char *)(arg3 + -0xc) = *(unsigned char *)(arg2 + -0x30);
            arg3[-0xb] = *(unsigned int *)(arg2 + -0x2c);
            arg3[-0x14] = *(unsigned int *)(arg2 + -0x50);
            arg3[-0x13] = *(unsigned int *)(arg2 + -0x4c);
            arg3[-0x12] = *(unsigned int *)(arg2 + -0x48);
            *(unsigned char *)(arg3 + -0x11) = *(unsigned char *)(arg2 + -0x44);
            arg3[-0x10] = *(unsigned int *)(arg2 + -0x40);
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
            arg3[0] = *(unsigned int *)(arg2);
            arg3[1] = *(unsigned int *)(arg2 + 4);
            arg3[2] = *(unsigned int *)(arg2 + 8);
            *(unsigned char *)(arg3 + 3) = *(unsigned char *)(arg2 + 0xc);
            arg3[4] = *(unsigned int *)(arg2 + 0x10);
        }
        while (i1 != 0);
    }
    return;
}
#pragma code_seg()




