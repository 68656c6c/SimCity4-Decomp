
struct E8_5FEA70 { int a, b; };
struct Tag_5FEA70 { Tag_5FEA70() {} };
E8_5FEA70 *__cdecl UCopy_0077AC20(const E8_5FEA70 *f, const E8_5FEA70 *l, E8_5FEA70 *r, const Tag_5FEA70 &t);
void *RZSTLAlloc(unsigned size);
struct V_5FEA70 {
    E8_5FEA70 *s, *f, *e;
    V_5FEA70(const V_5FEA70 &x);
};
#pragma code_seg(".text$005FEA70")
V_5FEA70::V_5FEA70(const V_5FEA70 &x)
{
    unsigned n = x.f - x.s;
    s = 0;
    f = 0;
    e = 0;
    E8_5FEA70 *p = 0;
    if (n != 0)
        p = (E8_5FEA70 *)RZSTLAlloc(n * sizeof(E8_5FEA70));
    s = p;
    f = p;
    e = p + n;
    f = UCopy_0077AC20(x.s, x.f, p, Tag_5FEA70());
}
#pragma code_seg()



