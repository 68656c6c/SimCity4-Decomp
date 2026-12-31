struct S_0044BF10 {
    void *vt; char *buf; char unknown_0x08[0xc];
    S_0044BF10 *Del(unsigned char fl);
};
void RZSTLFree(void *block);
#pragma code_seg(".text$0044BF10")
S_0044BF10 *S_0044BF10::Del(unsigned char fl)
{
    if (fl & 2)
    {
        int *b = (int *)this - 1;
        int n = *b;
        S_0044BF10 *e = this + n;
        if (--n >= 0)
        {
            int c = n + 1;
            do
            {
                --e;
                *(void * volatile *)&e->vt = (void *)0xa80810;
                char *eb = *(char * volatile *)&e->buf;
                if (eb)
                {
                    RZSTLFree(eb);
                }
            }
            while (--c);
        }
        if (fl & 1)
        {
            operator delete(b);
        }
        return (S_0044BF10 *)b;
    }
    *(void * volatile *)&vt = (void *)0xa80810;
    char *tb = *(char * volatile *)&buf;
    if (tb)
    {
        RZSTLFree(tb);
    }
    if (fl & 1)
    {
        operator delete(this);
    }
    return this;
}
#pragma code_seg()



