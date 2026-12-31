struct B94 { int *w0; long w4; int w8; char **end; int pad2[4]; char **beg; void grow(unsigned n, int f); void FUN_0049fa10(int *p); };
void *RZSTLAlloc(unsigned size);
#pragma code_seg(".text$0049FA10")
void B94::FUN_0049fa10(int *p)
{
    int b = p[0];
    int a;
    a = p[1];
    if ((unsigned)(end - beg) < 1)
    {
        grow(1, 1);
    }
    end[-1] = (char *)RZSTLAlloc(0x80);
    char ** c_23 = (char **)((int)end - 4);
    end = c_23;
    int base = (int)*c_23;
    w4 = base;
    w8 = base + 0x80;
    int *q = (int *)(w8 - 8);
    w0 = q;
    if (q != 0)
    {
        q[0] = b;
        q[1] = a;
    }
}
#pragma code_seg()


