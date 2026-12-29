//@@block 00618A70

struct E_8A70_00618A70 { int a; int b; int c; };
struct S_8A70_00618A70 {
    char pad_0xad[0x2c];
    short *vb; short *ve;
    void F6187d0_00618A70(int p, int b, int c);
    int F(E_8A70_00618A70 *p, int q, int n);
};
#pragma code_seg(".text$00618A70")
int S_8A70_00618A70::F(E_8A70_00618A70 *p, int q, int n)
{
    E_8A70_00618A70 *out = p;
    E_8A70_00618A70 *it = p;
    for (; n != 0; --n)
    {
        E_8A70_00618A70 *e = it++;
        e->b = ve - vb;
        F6187d0_00618A70(q, e->b, e->c);
        e->c = (ve - vb) - e->b;
        if (e->c != 0)
        {
            if (out != e)
                *out = *e;
            ++out;
        }
    }
    return out - p;
}
#pragma code_seg()



