//@@block 006A7AF0
































































void __cdecl Free_cf63_7AF0(void *);
struct H_7AF0 { int c; H_7AF0 *parent, *left, *right; };
struct Cmp_7AF0 {
    H_7AF0 *h; int n; int x;
    Cmp_7AF0(const Cmp_7AF0 &o);
    void Erase(H_7AF0 *);
    __forceinline ~Cmp_7AF0()
    {
        if (n) {
            Erase(h->parent);
            h->left = h;
            h->parent = 0;
            h->right = h;
            n = 0;
        }
        if (h) Free_cf63_7AF0(h);
    }
};
void __cdecl Inner_6a6da0(int *, int *, int *, Cmp_7AF0);
#pragma code_seg(".text$006A7AF0")
void __cdecl Heap_7AF0(int *first, int *last, Cmp_7AF0 comp)
{
    Inner_6a6da0(first, last, (int *)0, comp);
}













































































