//@@block 005BDA90
typedef unsigned int uint;
typedef unsigned int undefined4;
undefined4 *  FUN_005bda90(undefined4 *arg1, int arg2, undefined4 *arg3);

struct SLS5BD { undefined4 b, e, c; void Assign(undefined4 a, undefined4 e, undefined4 **c); };
#pragma code_seg(".text$005BDA90")
undefined4 *  FUN_005bda90(undefined4 *arg1, uint arg2, undefined4 *arg3)
{
    undefined4 *pu1;
    undefined4 *pu2;
    int i3;
    undefined4 *pu4;
    pu1 = arg3;
    pu2 = arg1;
    if (arg2 > 0)
    {
        pu4 = arg1 + 4;
        i3 = arg2;
        do
        {
            if (pu2 != (undefined4 *)0x0)
            {
                *pu2 = *pu1;
                pu4[-3] = pu1[1];
                SLS5BD *t = (SLS5BD *)(pu4 - 2);
                t->b = 0;
                t->e = 0;
                t->c = 0;
                t->Assign(pu1[2],pu1[3],&arg1);
            }
            pu2 = pu2 + 5;
            pu4 = pu4 + 5;
            i3 = i3 + -1;
        }
        while (i3 != 0);
    }
    return pu2;
}
#pragma code_seg()








