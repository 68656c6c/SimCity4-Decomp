//@@block 00831100
typedef unsigned int uint;
typedef unsigned short undefined2;
void __stdcall RenderGradient_00831100(uint *arg1, int arg2, int *arg3, int *arg4);

#pragma code_seg(".text$00831100")
void __stdcall RenderGradient_00831100(uint *arg1, int arg2, int *arg3, int *arg4)
{
    uint *pu1;
    int i2;
    int i3;
    int i4;
    uint u5;
    uint u9;
    uint u6;
    uint u7;
    undefined2 *pu8;
    uint u10;
    int i11;
    i2 = arg4[4];
    i3 = arg4[5] * 0x20;
    i4 = arg4[6] * 0x400;
    do
    {
        u5 = *arg1;
        uint uEnd = arg1[1];
        arg1 = arg1 + 2;
        u10 = u5 >> 0x10;
        u9 = u5 & 0xffff;
        uint c_132 = u10;
        pu8 = (undefined2 *)(arg3[1] * c_132 + u9 * 2 + *arg3);
        u6 = arg4[8] * c_132 + arg4[4] * u9 + *arg4;
        u7 = arg4[5] * u9 + arg4[9] * c_132 + arg4[1];
        u9 = arg4[2] + -0x80000000 + arg4[10] * c_132 + arg4[6] * u9;
        uint c_170 = u5;
        for (i11 = uEnd - c_170; i11 != 0; i11 = i11 + -1)
        {
            *pu8 = (short)((u9 & 0x7c000000) + (u7 & 0x3e00000) + (u6 & 0x1f0000) >> 0x10);
            pu8 = pu8 + 1;
            u6 = u6 + i2;
            u7 = u7 + i3;
            u9 = u9 + i4;
        }
        arg2 = arg2 + -1;
    }
    while (!(arg2 == 0));
    return;
}
#pragma code_seg()






