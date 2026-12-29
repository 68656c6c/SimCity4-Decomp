//@@block 005E1400
#include <math.h>
#pragma intrinsic(fabs)
extern const float DAT_00aa2e6c_005E1400;
struct V3_005E1400_005E1400 {
    float x, y, z;
    __forceinline bool Near(const V3_005E1400_005E1400& o) const {
        return fabs(x - o.x) < DAT_00aa2e6c_005E1400 && fabs(y - o.y) < DAT_00aa2e6c_005E1400 && fabs(z - o.z) < DAT_00aa2e6c_005E1400;
    }
};
struct G230_005E1400_005E1400 {
    V3_005E1400_005E1400 a, d;
    int Diff(const G230_005E1400_005E1400& r) const;
};
#pragma code_seg(".text$005E1400")
int G230_005E1400_005E1400::Diff(const G230_005E1400_005E1400& r) const {
    if (d.Near(r.d) && a.Near(r.a)) return 0;
    return 1;
}
#pragma code_seg()










