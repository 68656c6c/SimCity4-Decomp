typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_004706e0(undefined4 *arg1, int arg2, undefined4 *arg3);

#pragma code_seg(".text$004706E0")
void  FUN_004706e0(undefined4 *arg1, int arg2, undefined4 *arg3)
{
    int i1;
    int i2;
    i1 = (arg2 - (int)arg1) / 0x14;
    if (i1 >= 4)
    {
        i2 = (i1 - 4U >> 2) + 1;
        i1 = i1 + i2 * -4;
        do
        {
            *arg3 = *arg1;
            arg3[1] = arg1[1];
            arg3[2] = arg1[2];
            *(undefined1 *)(arg3 + 3) = *(undefined1 *)(arg1 + 3);
            arg3[4] = arg1[4];
            arg3[5] = arg1[5];
            arg3[6] = arg1[6];
            arg3[7] = arg1[7];
            *(undefined1 *)(arg3 + 8) = *(undefined1 *)(arg1 + 8);
            arg3[9] = arg1[9];
            arg3[10] = arg1[10];
            arg3[0xb] = arg1[0xb];
            arg3[0xc] = arg1[0xc];
            *(undefined1 *)(arg3 + 0xd) = *(undefined1 *)(arg1 + 0xd);
            arg3[0xe] = arg1[0xe];
            arg3[0xf] = arg1[0xf];
            arg3[0x10] = arg1[0x10];
            arg3[0x11] = arg1[0x11];
            *(undefined1 *)(arg3 + 0x12) = *(undefined1 *)(arg1 + 0x12);
            arg3[0x13] = arg1[0x13];
            arg1 = arg1 + 0x14;
            arg3 = arg3 + 0x14;
            i2 = i2 + -1;
        }
        while (i2 != 0);
    }
    if (0 < i1)
    {
        do
        {
            *arg3 = *arg1;
            arg3[1] = arg1[1];
            arg3[2] = arg1[2];
            *(undefined1 *)(arg3 + 3) = *(undefined1 *)(arg1 + 3);
            arg3[4] = arg1[4];
            arg1 = arg1 + 5;
            arg3 = arg3 + 5;
            i1 = i1 + -1;
        }
        while (i1 != 0);
    }
    return;
}
#pragma code_seg()
