struct E_1307_462_00464430_00464430 { int a; };
struct Tag_1307_462_00464430_00464430 {};
inline Tag_1307_462_00464430_00464430 MkTag_1307_462_00464430_00464430() { return Tag_1307_462_00464430_00464430(); }
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
void *__cdecl FUN_00407a50_00464430_00464430(const void *f, const void *l, void *d);
E_1307_462_00464430_00464430 *__cdecl FUN_004642e0_00464430_00464430(const E_1307_462_00464430_00464430 *f, const E_1307_462_00464430_00464430 *l, E_1307_462_00464430_00464430 *d, const Tag_1307_462_00464430_00464430 &);
E_1307_462_00464430_00464430 *__cdecl FUN_00464530_00464430_00464430(const E_1307_462_00464430_00464430 *f, const E_1307_462_00464430_00464430 *l, E_1307_462_00464430_00464430 *d, const Tag_1307_462_00464430_00464430 &);
struct V_1307_462_00464430_00464430 {
    E_1307_462_00464430_00464430 *s, *f, *e;
    unsigned size() const { return (unsigned)(f - s); }
    unsigned capacity() const { return (unsigned)(e - s); }
    __forceinline E_1307_462_00464430_00464430 *AllocCopy_00464430_00464430(unsigned n, const E_1307_462_00464430_00464430 *first, const E_1307_462_00464430_00464430 *last)
    {
        E_1307_462_00464430_00464430 *r = n ? (E_1307_462_00464430_00464430 *)RZSTLAlloc(n * sizeof(E_1307_462_00464430_00464430)) : 0;
        FUN_004642e0_00464430_00464430(first, last, r, Tag_1307_462_00464430_00464430());
        return r;
    }
    V_1307_462_00464430_00464430 &operator=(const V_1307_462_00464430_00464430 &x);
};
#pragma code_seg(".text$00464430")
V_1307_462_00464430_00464430 &V_1307_462_00464430_00464430::operator=(const V_1307_462_00464430_00464430 &x)
{
    if (&x != this) {
        const unsigned xlen = x.size();
        if (xlen > capacity()) {
            E_1307_462_00464430_00464430 *tmp = AllocCopy_00464430_00464430(xlen, x.s, x.f);
            if (s) RZSTLFree(s);
            s = tmp;
            e = s + xlen;
        } else if (size() >= xlen) {
            FUN_00407a50_00464430_00464430(x.s, x.f, s);
        } else {
            FUN_00407a50_00464430_00464430(x.s, x.s + size(), s);
            FUN_00464530_00464430_00464430(x.s + size(), x.f, f, MkTag_1307_462_00464430_00464430());
        }
        f = s + xlen;
    }
    return *this;
}
#pragma code_seg()









