unsigned char __fastcall FUN_007607f0(int arg1, int _edx, int *arg2);


void RZSTLFree(void *block);
struct W7_7607F0 { char Hit(int *r, int *d); };
#pragma code_seg(".text$007607F0")
unsigned char __fastcall FUN_007607f0(int arg1, int _edx, int *arg2)
{
    int i1;
    int i2;
    int *pi3;
    int i5;
    bool hit;
    int *pi7;
    int *pi9;
    i5 = *(int *)(arg1 + 0x34);
    i1 = *(int *)(arg1 + 0x38);
    hit = false;
    if (i5 != i1)
    {
        pi7 = (int *)(i5 + 0x1c);
        do
        {
            if (pi7[-1] >= *arg2 && pi7[-3] <= arg2[2] && *pi7 >= arg2[1] &&
                pi7[-2] <= arg2[3] && (pi9 = *(int **)pi7[-4], pi9 != (int *)pi7[-4]))
            {
                do
                {
                    if (((W7_7607F0 *)arg1)->Hit(arg2, pi9 + 2))
                    {
                        int *pi8 = pi9;
                        pi9 = (int *)*pi9;
                        i2 = *pi8;
                        pi3 = (int *)pi8[1];
                        *pi3 = i2;
                        *(int **)(i2 + 4) = pi3;
                        if (pi8[0xc])
                        {
                            RZSTLFree((void *)pi8[0xc]);
                        }
                        if (pi8[2] != 0)
                        {
                            RZSTLFree((void *)pi8[2]);
                        }
                        RZSTLFree((void *)((int)pi8));
                        hit = true;
                    }
                    else
                    {
                        pi9 = (int *)*pi9;
                    }
                }
                while (pi9 != (int *)pi7[-4]);
            }
            i5 = i5 + 0x38;
            pi7 = pi7 + 0xe;
        }
        while (i5 != i1);
    }
    return hit;
}
#pragma code_seg()



