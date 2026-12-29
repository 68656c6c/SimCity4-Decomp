//@@block 0079F760
int * __fastcall FUN_0079f760(int *arg1, int _edx, int *arg2);

struct RC921 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); };
__forceinline void Asg921(int *d, int *s)
{
    if (s != d)
    {
        int *n = (int *)*s;
        int *o = (int *)*d;
        if (n != o)
        {
            if (n) ((RC921 *)n)->vfn_0x4();
            *d = (int)n;
            if (o) ((RC921 *)o)->vfn_0x8();
        }
    }
}
#pragma code_seg(".text$0079F760")
int * __fastcall FUN_0079f760(int *arg1, int _edx, int *arg2)
{
    int *pi1;
    int *pi2;
    int *pi3;
    if (arg2 != arg1)
    {
        pi1 = (int *)*arg2;
        pi2 = (int *)*arg1;
        if (pi1 != pi2)
        {
            if (pi1 != (int *)0x0)
            {
                ((RC921 *)pi1)->vfn_0x4();
            }
            *arg1 = (int)pi1;
            if (pi2 != (int *)0x0)
            {
                ((RC921 *)pi2)->vfn_0x8();
            }
        }
    }
    Asg921(arg1 + 1, arg2 + 1);
    arg1[2] = arg2[2];
    arg1[3] = arg2[3];
    arg1[4] = arg2[4];
    arg1[5] = arg2[5];
    return arg1;
}
#pragma code_seg()








