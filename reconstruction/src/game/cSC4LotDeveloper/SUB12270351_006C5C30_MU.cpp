struct cSC4Rect_006C5C30 {
    int left, top, right, bottom;
    cSC4Rect_006C5C30(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
class cSC4LotDeveloper_006C5C30 {
public:
    virtual void vfn_0x00_006C5C30(); virtual void vfn_0x04_006C5C30(); virtual void vfn_0x08_006C5C30(); virtual void vfn_0x0c_006C5C30();
    virtual void vfn_0x10_006C5C30(); virtual void vfn_0x14_006C5C30(); virtual void vfn_0x18_006C5C30(); virtual void vfn_0x1c_006C5C30();
    virtual void vfn_0x20_006C5C30(); virtual void vfn_0x24_006C5C30(); virtual void vfn_0x28_006C5C30(); virtual void vfn_0x2c_006C5C30();
    virtual void vfn_0x30_006C5C30(); virtual void vfn_0x34_006C5C30(); virtual void vfn_0x38_006C5C30();
    virtual float GetTerrainAltitudeByVertex_006C5C30(int x, int z, bool flag);              // +0x3c
    char pad_0x04[0xcc];
    float flatTolerance;                                                 // +0xd0
    bool IsAreaFlat(const cSC4Rect_006C5C30 &area, bool flag);
};
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
#pragma code_seg(".text$006C5C30")
bool cSC4LotDeveloper_006C5C30::IsAreaFlat(const cSC4Rect_006C5C30 &area, bool flag)
{
    cSC4Rect_006C5C30 vertices_006C5C30(area.left, area.top, area.right + 1, area.bottom + 1);
    float height = GetTerrainAltitudeByVertex_006C5C30(area.left, area.top, true);
    for (int x = vertices_006C5C30.left; x <= vertices_006C5C30.right; x++) {
        for (int z = vertices_006C5C30.top; z <= vertices_006C5C30.bottom; z++) {
            if ((float)fabs(GetTerrainAltitudeByVertex_006C5C30(x, z, flag) - height) > flatTolerance)
                return false;
        }
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
