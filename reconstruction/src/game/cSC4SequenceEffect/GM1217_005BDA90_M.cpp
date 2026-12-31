typedef unsigned int uint;
unsigned int *  FUN_005bda90(unsigned int *arg1, int arg2, unsigned int *arg3);

struct SLS5BD { unsigned int b, e, c; void Assign(unsigned int a, unsigned int e, unsigned int **c); };
#pragma code_seg(".text$005BDA90")
unsigned int *  FUN_005bda90(unsigned int *arg1, uint arg2, unsigned int *arg3)
{
    unsigned int *pu1;
    unsigned int *pu2;
    int i3;
    unsigned int *pu4;
    pu1 = arg3;
    pu2 = arg1;
    if (arg2 > 0)
    {
        pu4 = arg1 + 4;
        i3 = arg2;
        do
        {
            if (pu2 != (unsigned int *)0x0)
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








