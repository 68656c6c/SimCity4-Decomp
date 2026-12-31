struct G269_E_006865B0 { char d[32]; void Cc_00686150(const G269_E_006865B0 *s); };
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
G269_E_006865B0 *__cdecl G269_Copy_00686260(G269_E_006865B0 *f, G269_E_006865B0 *l, G269_E_006865B0 *d, const bool *tag);
void __cdecl G269_Dtor_00685D30(G269_E_006865B0 *f, G269_E_006865B0 *l, const bool *tag);
struct G269_V_006865B0 {
    G269_E_006865B0 *start, *finish, *eos;
    static const unsigned &Max(const unsigned &a, const unsigned &b) { return a < b ? b : a; }
    void Ovf(G269_E_006865B0 *pos, const G269_E_006865B0 &x, int tag, unsigned fill, bool atend);
};
#pragma code_seg(".text$006865B0")
void G269_V_006865B0::Ovf(G269_E_006865B0 *pos, const G269_E_006865B0 &x, int tag, unsigned fill, bool atend)
{
    unsigned sz = finish - start;
    unsigned len = sz + Max(sz, fill);
    G269_E_006865B0 *ns = len ? (G269_E_006865B0 *)RZSTLAlloc(len * 32) : 0;
    G269_E_006865B0 *nf = ns;
    for (G269_E_006865B0 *p = start; p != pos; ++p, ++nf)
        if (nf) nf->Cc_00686150(p);
    if (fill == 1) {
        if (nf) nf->Cc_00686150(&x);
        ++nf;
    } else {
        for (unsigned n = fill; n > 0; --n, ++nf)
            if (nf) nf->Cc_00686150(&x);
    }
    if (!atend)
        nf = G269_Copy_00686260(pos, finish, nf, &atend);
    G269_Dtor_00685D30(start, finish, &atend);
    if (start) RZSTLFree(start);
    start = ns;
    finish = nf;
    eos = ns + len;
}
#pragma code_seg()
