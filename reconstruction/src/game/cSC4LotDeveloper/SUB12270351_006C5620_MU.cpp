// SC4 terrain query over a rectangle of cells: the vertices_006C5620 of the cells x0..x1
// are x0..x1 + 1.
struct cCellRect_006C5620_006C5620 {
    int left, top, right, bottom;
    cCellRect_006C5620_006C5620(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
class cSC4LotDeveloper_006C5620_006C5620 {
public:
    virtual void vfn_0x00_006C5620();
    virtual void vfn_0x04_006C5620();
    virtual void vfn_0x08_006C5620();
    virtual void vfn_0x0c_006C5620();
    virtual void vfn_0x10_006C5620();
    virtual void vfn_0x14_006C5620();
    virtual void vfn_0x18_006C5620();
    virtual void vfn_0x1c_006C5620();
    virtual void vfn_0x20_006C5620();
    virtual void vfn_0x24_006C5620();
    virtual void vfn_0x28_006C5620();
    virtual void vfn_0x2c_006C5620();
    virtual void vfn_0x30_006C5620();
    virtual void vfn_0x34_006C5620();
    virtual void vfn_0x38_006C5620();
    virtual float GetTerrainAltitudeByVertex_006C5620(int x, int z, bool includeWater);   // +0x3c
    float GetLowestOrHighestAreaAltitude(const cCellRect_006C5620_006C5620& cells, bool lowest, bool includeWater);
};
#pragma code_seg(".text$006C5620")
float cSC4LotDeveloper_006C5620_006C5620::GetLowestOrHighestAreaAltitude(const cCellRect_006C5620_006C5620& cells, bool lowest, bool includeWater)
{
    cCellRect_006C5620_006C5620 vertices_006C5620(cells.left, cells.top, cells.right + 1, cells.bottom + 1);
    float best = 3.4028235e38f;
    if (!lowest)
        best = -3.4028235e38f;
    for (int x = vertices_006C5620.left; x <= vertices_006C5620.right; x++) {
        for (int z = vertices_006C5620.top; z <= vertices_006C5620.bottom; z++) {
            float height = GetTerrainAltitudeByVertex_006C5620(x, z, includeWater);
            if (lowest) {
                if (best > height)
                    best = height;
            } else if (best < height) {
                best = height;
            }
        }
    }
    return best;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
