//@@block 0058A540
typedef unsigned int undefined4;
undefined4 *  FUN_0058a540(undefined4 *arg1, int arg2, undefined4 *arg3);
int FUN_00408a70(...);

struct S408a70_58a540 { void FUN_00408a70(undefined4, undefined4, void*); };
#pragma code_seg(".text$0058A540")
undefined4 *  FUN_0058a540(undefined4 *arg1, int arg2, undefined4 *arg3)
{
    int i1;
    undefined4 *pu2;
    undefined4 *pu3;
    undefined4 *pu4;
    i1 = arg2 - (int)arg1 >> 4;
    if (0 < i1)
    {
        pu4 = arg3 + 1;
        pu3 = arg1 + 1;
        pu2 = arg3;
        arg3 = (undefined4 *)i1;
        do
        {
            *pu2 = *arg1;
            if (pu3 != pu4)
            {
                ((S408a70_58a540*)pu4)->FUN_00408a70(*pu3,pu3[1],&arg3);
            }
            arg1 = arg1 + 4;
            pu3 = pu3 + 4;
            pu2 = pu2 + 4;
            pu4 = pu4 + 4;
            arg3 = (undefined4 *)((int)arg3 + -1);
        }
        while (arg3 != (undefined4 *)0x0);
        return pu2;
    }
    return arg3;
}
#pragma code_seg()





