//@@block 0043B580

struct E_0043B580 { int a[12]; };
struct V_0043B580 {
    E_0043B580 *start, *finish, *eos;
    E_0043B580 *Alloc_0043B290(unsigned n, E_0043B580 *f, E_0043B580 *l);
    V_0043B580 &operator=(const V_0043B580 &x);
};
E_0043B580 *__cdecl Copy_0043B360(E_0043B580 *f, E_0043B580 *l, E_0043B580 *d, void *tag, int z);
void __cdecl Destroy_0043B180(E_0043B580 *f, E_0043B580 *l, void *tag);
void __cdecl UCopy_0043B1D0(E_0043B580 *f, E_0043B580 *l, E_0043B580 *d, void *tag);
void __cdecl Free_0090CF63(void *p);
#pragma code_seg(".text$0043B580")
V_0043B580 &V_0043B580::operator=(const V_0043B580 &x)
{
    if (&x != this) {
        unsigned xlen = x.finish - x.start;
        if (xlen > (unsigned)(eos - start)) {
            E_0043B580 *tmp = Alloc_0043B290(xlen, x.start, x.finish);
            int tag;
            Destroy_0043B180(start, finish, &tag);
            if (start) Free_0090CF63(start);
            start = tmp;
            eos = start + xlen;
        } else if ((unsigned)(finish - start) >= xlen) {
            int tag;
            E_0043B580 *i = Copy_0043B360(x.start, x.finish, start, &tag, 0);
            Destroy_0043B180(i, finish, &tag);
        } else {
            int tag;
            Copy_0043B360(x.start, x.start + (finish - start), start, &tag, 0);
            UCopy_0043B1D0(x.start + (finish - start), x.finish, finish, &tag);
        }
        finish = start + xlen;
    }
    return *this;
}
#pragma code_seg()














