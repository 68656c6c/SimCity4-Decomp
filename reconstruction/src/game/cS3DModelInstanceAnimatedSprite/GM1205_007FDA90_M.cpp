//@@block 007FDA90
struct G41PP { unsigned short cur, max, val, p6; unsigned short *tab; unsigned short x; };
struct G41N { char pad_0xad[0xa4]; G41PP *p; int M(int idx); void BuildFrame(int); };
#pragma code_seg(".text$007FDA90")
int G41N::M(int idx)
{
    G41PP *q = p;
    if (q && q->cur != idx && idx < q->max)
    {
        q->cur = idx;
        q->val = q->tab[idx + 1] - q->tab[idx];
        BuildFrame(p->x);
        return 2;
    }
    return 0;
}
#pragma code_seg()





