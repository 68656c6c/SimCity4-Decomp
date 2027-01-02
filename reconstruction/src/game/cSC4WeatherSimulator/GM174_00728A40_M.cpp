#include "RandomIterator.h"
#include "SC4MessageIDs.h"
struct G174_Rc_00728A40 { int l, t, r, b; };
struct G174_WS_00728A40 {
    char unknown_0x00[0x2c];
    int r2c, r30;
    char pad_0x34[0x98 - 0x34];
    RandomIterator it;
    int cnt;
    void Cell(int a, int b);
    void Post(int m, void* o, int a, int b);
    void Moist(G174_Rc_00728A40* r);
    bool F(int a, int b);
};
#pragma code_seg(".text$00728A40")
bool G174_WS_00728A40::F(int a, int b)
{
    int n = cnt;
    bool flag = false;
    while (n != 0) {
        int x, y;
        if (it.GetNext(&x, &y)) {
            Cell(x, y);
            n--;
        } else {
            it.Reset(true);
            Post(kSC4MessageWeatherCycleCompleted, this, 0, 0);
            flag = true;
        }
    }
    G174_Rc_00728A40 r;
    r.l = 0; r.t = 0; r.r = r2c; r.b = r30;
    Moist(&r);
    return flag;
}
#pragma code_seg()
