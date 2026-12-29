//@@block 005F2D40
typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned int undefined4;
void __fastcall FUN_005f2d40_005F2D40(int arg1, int _edx, int arg2, uint arg3);

#pragma code_seg(".text$005F2D40")
void __fastcall FUN_005f2d40_005F2D40(int arg1, int _edx, int arg2, uint arg3)
{
    ushort *pu1;
    int i2;
    long i3;
    int i4;
    int i5;
    undefined4 loc_4;
    int cp1 = arg1;
    i2 = *(int *)(arg2 + 0x10);
    i3 = *(int *)(arg2 + 0xc);
    i4 = *(int *)(arg2 + 8);
    arg2 = *(int *)(arg2 + 0x14);
    if (i4 < 0)
    {
        i4 = 0;
    }
    if (i3 < 0)
    {
        i3 = 0;
    }
    i5 = *(int *)(cp1 + 0x10);
    if (i2 >= i5)
    {
        i2 = i5 + -1;
    }
    if (arg2 >= i5)
    {
        arg2 = i5 + -1;
    }
    if (i4 <= i2)
    {
        i5 = i4 * 0xc;
        loc_4 = (i2 - i4) + 1;
        do
        {
            if (i3 <= arg2)
            {
                i2 = i3 << 4;
                i4 = (arg2 - i3) + 1;
                do
                {
                    pu1 = (ushort *)(*(int *)((char *)*(int *)(cp1 + 0x14) + i5) + 0xc + i2);
                    *pu1 = *pu1 | (ushort)arg3;
                    i2 = i2 + 0x10;
                    i4 = i4 + -1;
                }
                while (i4 != 0);
            }
            i5 = i5 + 0xc;
            loc_4 = loc_4 + -1;
        }
        while (loc_4 != 0);
    }
    return;
}
#pragma code_seg()
