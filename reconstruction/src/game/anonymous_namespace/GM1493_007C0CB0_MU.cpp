//@@block 007C0CB0
struct E7_007C0CB0 *__cdecl FUN_007c0cb0_007C0CB0(struct E7_007C0CB0 *first, struct E7_007C0CB0 *middle, struct E7_007C0CB0 *last);
int FUN_00462c10(...);
int FUN_00462f00(...);
struct E7_007C0CB0 *__cdecl FUN_007c0c40_007C0CB0(struct E7_007C0CB0 *, struct E7_007C0CB0 *, struct E7_007C0CB0 *);
int FUN_0090cf63_007C0CB0(...);

struct E7_007C0CB0 {
    void *a; void *b; void *c;
    void FUN_00462f00(const E7_007C0CB0 *src);
    E7_007C0CB0 &FUN_00462c10(const E7_007C0CB0 &src);
};
#pragma code_seg(".text$007C0CB0")
E7_007C0CB0 *__cdecl FUN_007c0cb0_007C0CB0(E7_007C0CB0 *first, E7_007C0CB0 *middle, E7_007C0CB0 *last)
{
    int n = last - first;
    int k = middle - first;
    int l = n - k;
    E7_007C0CB0 *result = first + (last - middle);
    if (k == 0)
    {
        return last;
    }
    if (k == l)
    {
        FUN_007c0c40_007C0CB0(first, middle, middle);
        return result;
    }
    int m = n;
    int t = k;
    while (t != 0)
    {
        int r = m % t;
        m = t;
        t = r;
    }
    int d = m;
    for (int i = 0; i < d; i++)
    {
        E7_007C0CB0 tmp;
        tmp.FUN_00462f00(first);
        E7_007C0CB0 *p = first;
        if (k < l)
        {
            for (int j = 0; j < l / d; j++)
            {
                if (p > first + l)
                {
                    p->FUN_00462c10(*(p - l));
                    p -= l;
                }
                p->FUN_00462c10(*(p + k));
                p += k;
            }
        }
        else
        {
            for (int j = 0; j < k / d - 1; j++)
            {
                if (p < last - k)
                {
                    p->FUN_00462c10(*(p + k));
                    p += k;
                }
                p->FUN_00462c10(*(p - l));
                p -= l;
            }
        }
        p->FUN_00462c10(tmp);
        ++first;
        if (tmp.a)
        {
            FUN_0090cf63_007C0CB0(tmp.a);
        }
    }
    return result;
}
#pragma code_seg()



