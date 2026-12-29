//@@block 007075C0
void __fastcall FUN_007075c0(int *arg1);
int FUN_0090cf63(...);

struct Tr75_007075C0 { int *h; int cnt; void E_007049d0(int x); };
#pragma code_seg(".text$007075C0")
void __fastcall FUN_007075c0(int *arg1)
{
    int *n = *(int **)*arg1;
    if (n != (int *)*arg1)
    {
        do
        {
            int *cur = n;
            n = (int *)*n;
            if (cur[6] != 0)
            {
                FUN_0090cf63(cur[6]);
            }
            Tr75_007075C0 *t = (Tr75_007075C0 *)(cur + 3);
            if (t->cnt != 0)
            {
                int *x = (int *)t->h[1];
                while (x != 0)
                {
                    t->E_007049d0(x[3]);
                    int *y = (int *)x[2];
                    FUN_0090cf63(x);
                    x = y;
                }
                t->h[2] = (int)t->h;
                t->h[1] = 0;
                t->h[3] = (int)t->h;
                t->cnt = 0;
            }
            if (t->h != 0)
            {
                FUN_0090cf63(t->h);
            }
            FUN_0090cf63(cur);
        }
        while (n != (int *)*arg1);
    }
    *(int *)*arg1 = *arg1;
    *(int *)(*arg1 + 4) = *arg1;
    return;
}
#pragma code_seg()




