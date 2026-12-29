typedef unsigned int undefined4;
int FUN_007adf40(...);
int FUN_007ae8d0(...);
void  FUN_007aed00(int arg1, int arg2, undefined4 arg3);

#pragma code_seg(".text$007AED00")
void  FUN_007aed00(int arg1, int arg2, undefined4 arg3)
{
    int i1;
    int i2;
    if (arg1 != arg2)
    {
        i1 = (arg2 - arg1) / 0xc;
        i2 = 0;
        if (i1 != 1)
        {
            do
            {
                i2 = i2 + 1;
                i1 = i1 >> 1;
            }
            while (i1 != 1);
        }
        FUN_007ae8d0(arg1,arg2,0,i2 * 2,arg3);
        FUN_007adf40(arg1,arg2,arg3);
    }
    return;
}
#pragma code_seg()
