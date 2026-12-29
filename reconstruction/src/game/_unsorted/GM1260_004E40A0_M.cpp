//@@block 004E40A0

struct E_004E40A0 { int a, b, c; };
struct V_004E40A0 {
    E_004E40A0 *start, *finish, *eos;
    E_004E40A0 *Alloc_004E4040(unsigned n, E_004E40A0 *f, E_004E40A0 *l);
    V_004E40A0 &operator=(const V_004E40A0 &x);
};
E_004E40A0 *__cdecl Copy_006C10A0(E_004E40A0 *f, E_004E40A0 *l, E_004E40A0 *d, void *tag, int z);
void __cdecl Destroy_00459170(E_004E40A0 *f, E_004E40A0 *l, void *tag);
void __cdecl UCopy_00699150(E_004E40A0 *f, E_004E40A0 *l, E_004E40A0 *d, void *tag);
void __cdecl Free_0090CF63(void *p);
#pragma code_seg(".text$004E40A0")
V_004E40A0 &V_004E40A0::operator=(const V_004E40A0 &x)
{
    if (&x != this) {
        unsigned xlen = x.finish - x.start;
        if (xlen > (unsigned)(eos - start)) {
            E_004E40A0 *tmp = Alloc_004E4040(xlen, x.start, x.finish);
            int tag;
            Destroy_00459170(start, finish, &tag);
            if (start) Free_0090CF63(start);
            start = tmp;
            eos = start + xlen;
        } else if ((unsigned)(finish - start) >= xlen) {
            int tag;
            E_004E40A0 *i = Copy_006C10A0(x.start, x.finish, start, &tag, 0);
            Destroy_00459170(i, finish, &tag);
        } else {
            int tag;
            Copy_006C10A0(x.start, x.start + (finish - start), start, &tag, 0);
            UCopy_00699150(x.start + (finish - start), x.finish, finish, &tag);
        }
        finish = start + xlen;
    }
    return *this;
}
#pragma code_seg()










