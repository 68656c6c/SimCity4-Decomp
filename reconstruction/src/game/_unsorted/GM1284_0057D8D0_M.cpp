//@@block 0057D8D0
int * __stdcall FUN_0057d8d0(int *arg1, int arg2, int *arg3);
int FUN_0090cf54(...);

struct G1284R_0057D8D0 { virtual void vfn_0x0(); virtual void AddRef(); };
#pragma code_seg(".text$0057D8D0")
int * __stdcall FUN_0057d8d0(int *arg1, int arg2, int *arg3)
{
    int *pi1;
    int *pi2;
    pi2 = (int *)FUN_0090cf54(0x1c);
    int *v = pi2 + 2;
    if (v != (int *)0x0)
    {
        v[0] = arg3[0];
        v[1] = arg3[1];
        v[2] = arg3[2];
        v[3] = arg3[3];
        int *p = (int *)arg3[4];
        v[4] = (int)p;
        if (p != (int *)0x0)
        {
            ((G1284R_0057D8D0 *)p)->AddRef();
        }
    }
    pi1 = *(int **)(arg2 + 4);
    *pi2 = arg2;
    pi2[1] = (int)pi1;
    *pi1 = (int)pi2;
    *(int **)(arg2 + 4) = pi2;
    *arg1 = (int)pi2;
    return arg1;
}
#pragma code_seg()




