unsigned int *  FUN_0058a540(unsigned int *arg1, int arg2, unsigned int *arg3);
int FUN_00408a70(...);

struct S408a70_58a540 { void FUN_00408a70(unsigned int, unsigned int, void*); };
#pragma code_seg(".text$0058A540")
unsigned int *  FUN_0058a540(unsigned int *arg1, int arg2, unsigned int *arg3)
{
    int i1;
    unsigned int *pu2;
    unsigned int *pu3;
    unsigned int *pu4;
    i1 = arg2 - (int)arg1 >> 4;
    if (0 < i1)
    {
        pu4 = arg3 + 1;
        pu3 = arg1 + 1;
        pu2 = arg3;
        arg3 = (unsigned int *)i1;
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
            arg3 = (unsigned int *)((int)arg3 + -1);
        }
        while (arg3 != (unsigned int *)0x0);
        return pu2;
    }
    return arg3;
}
#pragma code_seg()





