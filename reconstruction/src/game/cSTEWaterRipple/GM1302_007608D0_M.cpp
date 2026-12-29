//@@block 007608D0

struct TP_007608D0 { int a, b, c, d; };
struct Tag_007608D0 { Tag_007608D0() {} };
TP_007608D0 * __cdecl Cp_007257C0(TP_007608D0 *f, TP_007608D0 *l, TP_007608D0 *r, const Tag_007608D0 &t, int *d);
struct TPV_007608D0 {
    TP_007608D0 *first; TP_007608D0 *last; TP_007608D0 *end;
    void FillIns_005E0700(TP_007608D0 *pos, unsigned n, const TP_007608D0 &x);
    void Resize(unsigned n);
    __forceinline void Erase(TP_007608D0 *f, TP_007608D0 *l) {
        TP_007608D0 *i = Cp_007257C0(l, last, f, Tag_007608D0(), 0);
        last = i;
    }
};
#pragma code_seg(".text$007608D0")
void TPV_007608D0::Resize(unsigned n)
{
    TP_007608D0 x;
    unsigned sz = last - first;
    if (n < sz) Erase(first + n, last);
    else FillIns_005E0700(last, n - sz, x);
}
#pragma code_seg()




