void *RZSTLAlloc(unsigned size);
struct G120_00530A20 {
    char unknown_0x00[0xc];
    void **node;
    char pad_0x10[0x20 - 0x10];
    void **map;
    void Reserve_004321B0(unsigned n, bool b);
    void M(unsigned n);
};
#pragma code_seg(".text$00530A20")
void G120_00530A20::M(unsigned n)
{
    unsigned nn = (n + 41) / 42;
    if (nn > (unsigned)(node - map))
        Reserve_004321B0(nn, true);
    for (unsigned i = 1; i <= nn; ++i)
        *(node - i) = RZSTLAlloc(0x7e);
}
#pragma code_seg()
