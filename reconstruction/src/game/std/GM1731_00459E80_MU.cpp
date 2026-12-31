void *RZSTLAlloc(unsigned size);
struct V121_00459E80_00459E80 {
    char *b, *e, *cap;
    V121_00459E80_00459E80(const V121_00459E80_00459E80 &o);
};
#pragma code_seg(".text$00459E80")
V121_00459E80_00459E80::V121_00459E80_00459E80(const V121_00459E80_00459E80 &o)
{
    int n = o.e - o.b;
    b = 0;
    e = 0;
    cap = 0;
    char *p = n ? (char *)RZSTLAlloc(n) : 0;
    cap = p + n;
    b = p;
    e = p;
    const char *s = o.b;
    for (int k = o.e - o.b; k > 0; --k)
    {
        *p = *s;
        ++s;
        ++p;
    }
    e = p;
}
#pragma code_seg()
