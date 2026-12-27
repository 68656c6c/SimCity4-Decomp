template <class T> struct SC4Point_00743460 { T x, y; };
template <class T> struct SC4Rect_00743460
{
    T left, top, right, bottom;
    // the rectangle spanned by two corners given in any order
    SC4Rect_00743460(const SC4Point_00743460<T> &a, const SC4Point_00743460<T> &b)
    {
        if (a.x > b.x) { left = b.x; right = a.x; } else { left = a.x; right = b.x; }
        if (a.y > b.y) { top = b.y; bottom = a.y; } else { top = a.y; bottom = b.y; }
    }
};
struct cSTETerrain_00743460
{
    virtual void vfn_0x00_00743460(); virtual void vfn_0x04_00743460(); virtual void vfn_0x08_00743460(); virtual void vfn_0x0c_00743460();
    virtual void vfn_0x10_00743460(); virtual void vfn_0x14_00743460(); virtual void vfn_0x18_00743460(); virtual void vfn_0x1c_00743460();
    virtual void vfn_0x20_00743460(); virtual void vfn_0x24_00743460(); virtual void vfn_0x28_00743460(); virtual void vfn_0x2c_00743460();
    virtual void vfn_0x30_00743460(); virtual void vfn_0x34_00743460(); virtual void vfn_0x38_00743460(); virtual void vfn_0x3c_00743460();
    virtual void vfn_0x40_00743460(); virtual void vfn_0x44_00743460(); virtual void vfn_0x48_00743460(); virtual void vfn_0x4c_00743460();
    virtual void vfn_0x50_00743460(); virtual void vfn_0x54_00743460(); virtual void vfn_0x58_00743460(); virtual void vfn_0x5c_00743460();
    virtual void vfn_0x60_00743460(); virtual void vfn_0x64_00743460(); virtual void vfn_0x68_00743460(); virtual void vfn_0x6c_00743460();
    virtual void vfn_0x70_00743460(); virtual void vfn_0x74_00743460(); virtual void vfn_0x78_00743460(); virtual void vfn_0x7c_00743460();
    virtual void vfn_0x80_00743460(); virtual void vfn_0x84_00743460(); virtual void vfn_0x88_00743460(); virtual void vfn_0x8c_00743460();
    virtual void vfn_0x90_00743460(); virtual void vfn_0x94_00743460(); virtual void vfn_0x98_00743460(); virtual void vfn_0x9c_00743460();
    virtual void vfn_0xa0_00743460(); virtual void vfn_0xa4_00743460(); virtual void vfn_0xa8_00743460(); virtual void vfn_0xac_00743460();
    virtual void vfn_0xb0_00743460(); virtual void vfn_0xb4_00743460(); virtual void vfn_0xb8_00743460(); virtual void vfn_0xbc_00743460();
    virtual void vfn_0xc0_00743460(); virtual void vfn_0xc4_00743460(); virtual void vfn_0xc8_00743460(); virtual void vfn_0xcc_00743460();
    virtual void vfn_0xd0_00743460(); virtual void vfn_0xd4_00743460(); virtual void vfn_0xd8_00743460(); virtual void vfn_0xdc_00743460();
    virtual void vfn_0xe0_00743460(); virtual void vfn_0xe4_00743460(); virtual void vfn_0xe8_00743460(); virtual void vfn_0xec_00743460();
    virtual void vfn_0xf0_00743460(); virtual void vfn_0xf4_00743460(); virtual void vfn_0xf8_00743460(); virtual void vfn_0xfc_00743460();
    virtual void vfn_0x100_00743460(); virtual void vfn_0x104_00743460(); virtual void vfn_0x108_00743460(); virtual void vfn_0x10c_00743460();
    virtual void vfn_0x110_00743460(int first, int second, SC4Rect_00743460<int> *area, int fourth);
    virtual void vfn_0x114(int first, int second, const SC4Point_00743460<int> *corner, const SC4Point_00743460<int> *otherCorner, int fourth);
    char pad_0x04[0x24];
    unsigned vertexCountX; // +0x28
    unsigned vertexCountZ; // +0x2c
};
#pragma code_seg(".text$00743460")
void cSTETerrain_00743460::vfn_0x114(int first, int second, const SC4Point_00743460<int> *corner, const SC4Point_00743460<int> *otherCorner, int fourth)
{
    SC4Rect_00743460<int> area(*corner, *otherCorner);
    area.right++;
    area.bottom++;
    if (area.right > vertexCountX)
        area.right = vertexCountX;
    if (area.bottom > vertexCountZ)
        area.bottom = vertexCountZ;
    vfn_0x110_00743460(first, second, &area, fourth);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
