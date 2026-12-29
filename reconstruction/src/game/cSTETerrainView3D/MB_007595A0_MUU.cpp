//@@block 007595A0
extern unsigned DAT_00b4c744, DAT_00b4c748, DAT_00b4c74c, DAT_00b4c750, DAT_00b4c754_007595A0_007595A0;
extern float DAT_00b4c734, DAT_00b4c730_007595A0_007595A0;
extern int DAT_00b4c728, DAT_00b4c720, DAT_00b4c724, DAT_00b4c72c, DAT_00b4c710, DAT_00b4c714, DAT_00b4c718, DAT_00b4c71c_007595A0_007595A0;
void __cdecl G220_Sub_00758750_007595A0_007595A0();
void __cdecl G220_Sub_00758EA0_007595A0_007595A0();
#pragma code_seg(".text$007595A0")
void __cdecl G220_Cache_007595A0_007595A0_007595A0(unsigned a, unsigned b)
{
    if (DAT_00b4c744 != a || DAT_00b4c748 != b)
    {
        DAT_00b4c744 = a;
        DAT_00b4c748 = b;
        DAT_00b4c74c = a + 1;
        DAT_00b4c750 = b + 1;
        DAT_00b4c754_007595A0_007595A0 = DAT_00b4c750 * DAT_00b4c74c;
        unsigned a1 = DAT_00b4c74c;
        int pr = DAT_00b4c754_007595A0_007595A0;
        DAT_00b4c734 = (float)a * 16.0f;
        DAT_00b4c730_007595A0_007595A0 = (float)b * 16.0f;
        DAT_00b4c720 = a1 * b;
        DAT_00b4c724 = pr - 1;
        DAT_00b4c728 = a;
        DAT_00b4c72c = 0;
        DAT_00b4c710 = 1;
        DAT_00b4c714 = -(int)a1;
        DAT_00b4c718 = -1;
        DAT_00b4c71c_007595A0_007595A0 = a1;
        G220_Sub_00758750_007595A0_007595A0();
        G220_Sub_00758EA0_007595A0_007595A0();
    }
}
#pragma code_seg()
