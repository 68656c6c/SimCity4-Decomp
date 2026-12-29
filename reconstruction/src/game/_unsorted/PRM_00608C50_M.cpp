typedef unsigned int uint;
int  FUN_00608c50(uint arg1);

#pragma code_seg(".text$00608C50")
int  FUN_00608c50(uint arg1)
{
    uint u1;
    uint u2;
    uint u3;
    uint u4;
    u3 = arg1 & 0xff;
    u4 = arg1 >> 8 & 0xff;
    u1 = arg1 >> 0x10 & 0xff;
    u2 = arg1 >> 0x18;
    if ((u3 > 0) && (u3 < 4))
    {
        u3 = 4 - u3;
    }
    if ((u4 > 0) && (u4 < 4))
    {
        u4 = 4 - u4;
    }
    if ((u1 > 0) && (u1 < 4))
    {
        u1 = 4 - u1;
    }
    if ((u2 > 0) && (u2 < 4))
    {
        u2 = 4 - u2;
    }
    return ((u1 * 0x100 + u2) * 0x100 + u3) * 0x100 + u4;
}
#pragma code_seg()
