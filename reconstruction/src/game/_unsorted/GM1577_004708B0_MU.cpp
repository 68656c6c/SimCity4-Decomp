char *  FUN_004708b0_004708B0(int arg1, int arg2, char *arg3);

#pragma code_seg(".text$004708B0")
char *  FUN_004708b0_004708B0(int arg1, int arg2, char *arg3)
{
    char *pc1;
    {
        unsigned int *pu3;
        char *pc2;
        int i4;
        i4 = (arg2 - arg1) / 0x38;
        if (i4 >= 4)
        {
            unsigned i5;
            i5 = (i4 - 4U >> 2) + 1;
            pc2 = arg3 + -0x20;
            pu3 = (unsigned int *)(arg2 + -0x20);
            arg3 = arg3 + i5 * -0xe0;
            arg2 = arg2 + i5 * -0xe0;
            i4 = i4 + i5 * -4;
            do
            {
                pc2[-0x18] = pc2[-0x18] + '\x01';
                *(unsigned int *)(pc2 + -0x14) = pu3[-5];
                *(unsigned int *)(pc2 + -0x10) = pu3[-4];
                *(unsigned int *)(pc2 + -0xc) = pu3[-3];
                *(unsigned int *)(pc2 + -8) = pu3[-2];
                *(unsigned int *)(pc2 + -4) = pu3[-1];
                *(unsigned int *)pc2 = *pu3;
                *(unsigned int *)(pc2 + 4) = pu3[1];
                *(unsigned int *)(pc2 + 8) = pu3[2];
                *(unsigned int *)(pc2 + 0xc) = pu3[3];
                *(unsigned int *)(pc2 + 0x10) = pu3[4];
                *(unsigned int *)(pc2 + 0x14) = pu3[5];
                *(unsigned int *)(pc2 + 0x18) = pu3[6];
                {
                    *(unsigned int *)(pc2 + 0x1c) = pu3[7];
                }
                pc2[-0x17] = *(char *)((int)pu3 + -0x17);
                pc2[-0x50] = pc2[-0x50] + '\x01';
                *(unsigned int *)(pc2 + -0x4c) = pu3[-0x13];
                *(unsigned int *)(pc2 + -0x48) = pu3[-0x12];
                *(unsigned int *)(pc2 + -0x44) = pu3[-0x11];
                *(unsigned int *)(pc2 + -0x40) = pu3[-0x10];
                *(unsigned int *)(pc2 + -0x3c) = pu3[-0xf];
                *(unsigned int *)(pc2 + -0x38) = pu3[-0xe];
                *(unsigned int *)(pc2 + -0x34) = pu3[-0xd];
                *(unsigned int *)(pc2 + -0x30) = pu3[-0xc];
                *(unsigned int *)(pc2 + -0x2c) = pu3[-0xb];
                *(unsigned int *)(pc2 + -0x28) = pu3[-10];
                *(unsigned int *)(pc2 + -0x24) = pu3[-9];
                *(unsigned int *)(pc2 + -0x20) = pu3[-8];
                *(unsigned int *)(pc2 + -0x1c) = pu3[-7];
                pc2[-0x4f] = *(char *)((int)pu3 + -0x4f);
                pc2[-0x88] = pc2[-0x88] + '\x01';
                *(unsigned int *)(pc2 + -0x84) = pu3[-0x21];
                *(unsigned int *)(pc2 + -0x80) = pu3[-0x20];
                *(unsigned int *)(pc2 + -0x7c) = pu3[-0x1f];
                *(unsigned int *)(pc2 + -0x78) = pu3[-0x1e];
                *(unsigned int *)(pc2 + -0x74) = pu3[-0x1d];
                *(unsigned int *)(pc2 + -0x70) = pu3[-0x1c];
                *(unsigned int *)(pc2 + -0x6c) = pu3[-0x1b];
                *(unsigned int *)(pc2 + -0x68) = pu3[-0x1a];
                *(unsigned int *)(pc2 + -100) = pu3[-0x19];
                *(unsigned int *)(pc2 + -0x60) = pu3[-0x18];
                *(unsigned int *)(pc2 + -0x5c) = pu3[-0x17];
                *(unsigned int *)(pc2 + -0x58) = pu3[-0x16];
                *(unsigned int *)(pc2 + -0x54) = pu3[-0x15];
                pc2[-0x87] = *(char *)((int)pu3 + -0x87);
                pc2[-0xc0] = pc2[-0xc0] + '\x01';
                *(unsigned int *)(pc2 + -0xbc) = pu3[-0x2f];
                *(unsigned int *)(pc2 + -0xb8) = pu3[-0x2e];
                *(unsigned int *)(pc2 + -0xb4) = pu3[-0x2d];
                *(unsigned int *)(pc2 + -0xb0) = pu3[-0x2c];
                *(unsigned int *)(pc2 + -0xac) = pu3[-0x2b];
                *(unsigned int *)(pc2 + -0xa8) = pu3[-0x2a];
                *(unsigned int *)(pc2 + -0xa4) = pu3[-0x29];
                *(unsigned int *)(pc2 + -0xa0) = pu3[-0x28];
                *(unsigned int *)(pc2 + -0x9c) = pu3[-0x27];
                *(unsigned int *)(pc2 + -0x98) = pu3[-0x26];
                *(unsigned int *)(pc2 + -0x94) = pu3[-0x25];
                *(unsigned int *)(pc2 + -0x90) = pu3[-0x24];
                *(unsigned int *)(pc2 + -0x8c) = pu3[-0x23];
                pc2[-0xbf] = *(char *)((int)pu3 + -0xbf);
                pu3 = pu3 + -0x38;
                pc2 = pc2 + -0xe0;
                i5 = i5 + -1;
            }
            while (i5 != 0);
        }
        if (0 < i4)
        {
            pc2 = arg3 + 0x18;
            pu3 = (unsigned int *)(arg2 + 0x18);
            do
            {
                pc2 = pc2 + -0x38;
                pu3 = pu3 + -0xe;
                arg3 = arg3 + -0x38;
                *arg3 = *arg3 + 1;
                i4 = i4 + -1;
                *(unsigned int *)(pc2 + -0x14) = pu3[-5];
                *(unsigned int *)(pc2 + -0x10) = pu3[-4];
                *(unsigned int *)(pc2 + -0xc) = pu3[-3];
                *(unsigned int *)(pc2 + -8) = pu3[-2];
                *(unsigned int *)(pc2 + -4) = pu3[-1];
                *(unsigned int *)pc2 = *pu3;
                *(unsigned int *)(pc2 + 4) = pu3[1];
                *(unsigned int *)(pc2 + 8) = pu3[2];
                *(unsigned int *)(pc2 + 0xc) = pu3[3];
                *(unsigned int *)(pc2 + 0x10) = pu3[4];
                *(unsigned int *)(pc2 + 0x14) = pu3[5];
                *(unsigned int *)(pc2 + 0x18) = pu3[6];
                *(unsigned int *)(pc2 + 0x1c) = pu3[7];
                pc2[-0x17] = *(char *)((int)pu3 + -0x17);
            }
            while (i4 != 0);
        }
    }
    return arg3;
}
#pragma code_seg()


