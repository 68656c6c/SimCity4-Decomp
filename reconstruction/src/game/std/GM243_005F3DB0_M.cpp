struct G243_E_005F3DB0 { char d[0xc]; void Cc_5f3690(const G243_E_005F3DB0 *s); };
void *RZSTLAlloc(unsigned size);
void __cdecl G243_Dtor_5f3d70(G243_E_005F3DB0 *f, G243_E_005F3DB0 *l, const bool *tag);
void RZSTLFree(void *block);
G243_E_005F3DB0 *__cdecl G243_Copy_5f38c0(G243_E_005F3DB0 *f, G243_E_005F3DB0 *l, G243_E_005F3DB0 *d, const bool *tag);
G243_E_005F3DB0 *__cdecl G243_Fill_5f37e0(G243_E_005F3DB0 *d, unsigned n, const G243_E_005F3DB0 *x, const bool *tag);
struct G243_V_005F3DB0 {
    G243_E_005F3DB0 *start, *finish, *eos;
    static const unsigned &Max(const unsigned &a, const unsigned &b) { return a < b ? b : a; }
    void Ovf(G243_E_005F3DB0 *pos, const G243_E_005F3DB0 &x, int tag, unsigned fill, bool atend);
};
#pragma code_seg(".text$005F3DB0")
void G243_V_005F3DB0::Ovf(G243_E_005F3DB0 *pos, const G243_E_005F3DB0 &x, int tag, unsigned fill, bool atend)
{
    unsigned sz = finish - start;
    unsigned len = sz + Max(sz, fill);
    G243_E_005F3DB0 *ns = len ? (G243_E_005F3DB0 *)RZSTLAlloc(len * 0xc) : 0;
    G243_E_005F3DB0 *nf = G243_Copy_5f38c0(start, pos, ns, &atend);
    if (fill == 1) {
        if (nf) nf->Cc_5f3690(&x);
        ++nf;
    } else
        nf = G243_Fill_5f37e0(nf, fill, &x, &atend);
    if (!atend)
        nf = G243_Copy_5f38c0(pos, finish, nf, &atend);
    G243_Dtor_5f3d70(start, finish, &atend);
    if (start) RZSTLFree(start);
    start = ns;
    finish = nf;
    eos = ns + len;
}
#pragma code_seg()
