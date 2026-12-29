//@@block 007382E0
void FUN_0090cf63_007382E0(void *);
struct G189N_007382E0_007382E0 { G189N_007382E0_007382E0 *next; int key; };
struct G189S_007382E0_007382E0 {
    char pad_0xad[0xe4]; int shift; int w; long pad2; G189N_007382E0_007382E0 **tab;
    void F(int id, int *r);
};
#pragma code_seg(".text$007382E0")
void G189S_007382E0_007382E0::F(int id, int *r)
{
    int m = (1 << shift) - 1;
    int x0 = r[0] >> shift;
    int y0 = r[1] >> shift;
    int x1 = (r[2] + m) >> shift;
    int y1 = (r[3] + m) >> shift;
    for (int y = y0; y < y1; y++)
    {
        for (int x = x0; x < x1; x++)
        {
            G189N_007382E0_007382E0 **pp = &tab[w * y + x];
            while (pp)
            {
                G189N_007382E0_007382E0 *n = *pp;
                if (!n)
                    break;
                if (n->key == id)
                {
                    *pp = n->next;
                    FUN_0090cf63_007382E0(n);
                }
                else
                    pp = &n->next;
            }
        }
    }
}
#pragma code_seg()




