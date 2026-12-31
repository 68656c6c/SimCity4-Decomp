struct R79_0079AE30 { int l, t, r, b; int W() const { return r - l; } int H() const { return b - t; } };
struct S79AE30_0079AE30 {
    char unknown_0x00[0xa8];
    R79_0079AE30 rc;
    char unknown_0xb8[0x28];
    int w;
    bool In(int x, int y) const { return x >= 0 && y >= 0 && x < rc.W() && y < rc.H(); }
    bool IsPointInWindowWindowCoordinates(int x, int y);
};
#pragma code_seg(".text$0079AE30")
bool S79AE30_0079AE30::IsPointInWindowWindowCoordinates(int x, int y)
{
    if (!In(x, y))
        return false;
    int m = rc.W() - w;
    if (x >= m) return true;
    return false;
}
#pragma code_seg()



