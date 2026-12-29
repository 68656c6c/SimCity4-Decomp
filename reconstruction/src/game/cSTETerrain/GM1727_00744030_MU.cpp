//@@block 00744030
struct G158C_00744030_00744030 { float f; char pad_0xad[32]; };
struct G158G_00744030_00744030 { char pad_0xad[0x18]; G158C_00744030_00744030 *cells; };
struct G158_00744030_00744030 {
    char pad_0xad[0x24];
    G158G_00744030_00744030 *g;
    unsigned w, h;
    char pad_0xad2[8];
    unsigned stride;
    __forceinline bool In(unsigned x, unsigned y) { return x < w && y < h; }
    bool CellHasLand(unsigned x, unsigned y);
};
#pragma code_seg(".text$00744030")
bool G158_00744030_00744030::CellHasLand(unsigned x, unsigned y)
{
    if (!In(x, y)) return false;
    unsigned i = stride * y + x;
    G158C_00744030_00744030 *c = g->cells;
    return c[i].f <= 0.0f || c[i + 1].f <= 0.0f || c[i + stride].f <= 0.0f || c[i + stride + 1].f <= 0.0f;
}
#pragma code_seg()



