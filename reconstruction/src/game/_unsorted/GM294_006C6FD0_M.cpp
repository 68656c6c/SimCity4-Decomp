struct B94_006C6FD0 { int pad[3]; int *end; int pad2[4]; int *beg; void grow(unsigned n, int f); void FUN_006c6fd0(int n); };
void *RZSTLAlloc(unsigned size);
#pragma code_seg(".text$006C6FD0")
void B94_006C6FD0::FUN_006c6fd0(int n)
{
    unsigned c = (n + 0x1fU) >> 5;
    if (c > (unsigned)(end - beg)) grow(c, 1);
    if (c >= 1) {
        int i = 4;
        do {
            void *p = RZSTLAlloc(0x80);
            int *q = (int *)((char *)end - i);
            i += 4;
            c--;
            *q = (int)p;
        } while (c != 0);
    }
}
#pragma code_seg()
