// NM 00714AA0 GetBackgroundTraffic: decl order (zs, ze, int m0, ushort m1) fixes slot packing; 4 sbs lines left (was 28): orig zero-extends m0 with 'xor ebp,ebp; mov bp,[ecx]' + later store, ours movzx
//@@block 00714AA0
template<class T> __forceinline const T& tmax_00714AA0(const T& a, const T& b) { return a < b ? b : a; }
template<class T> __forceinline const T& tmin_00714AA0(const T& a, const T& b) { return b < a ? b : a; }
struct cSC4TrafficSimulator_00714AA0 {
    char pad_0xad[0x24];
    int m24;
    unsigned short GetCell_00714AA0(int x, int z, int layer);
    short GetBackgroundTraffic(int x, int z);
};
#pragma code_seg(".text$00714AA0")
short cSC4TrafficSimulator_00714AA0::GetBackgroundTraffic(int x, int z)
{
    int cx = x * 4;
    int cz = z * 4;
    int zs = tmax_00714AA0(cz - 2, 0);
    int ze = tmin_00714AA0(cz + 6, m24);
    unsigned short m0 = 0;
    unsigned short m1 = 0;
    for (int zz = zs; zz < ze; ++zz)
    {
        int xs, xe;
        if (zz < cz || zz >= cz + 4)
        {
            xs = cx;
            xe = cx + 4;
        }
        else
        {
            xs = tmax_00714AA0(cx - 2, 0);
            xe = cx + 6;
        }
        for (int xx = xs; xx < xe; ++xx)
        {
            unsigned short a = GetCell_00714AA0(xx, zz, 0);
            unsigned short b = GetCell_00714AA0(xx, zz, 1);
            m0 = tmax_00714AA0(a, m0);
            m1 = tmax_00714AA0(b, m1);
        }
    }
    return m1 + m0;
}
// submitted: wave26-a; model claude-opus-5-5
