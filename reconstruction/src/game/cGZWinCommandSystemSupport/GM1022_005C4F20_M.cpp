#include "cRZTimer.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct CWin {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int GetX(); virtual int GetY(); };
struct CCb {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void Done(int); };
struct cGZWinCommandSystemSupport {
    void LowLevelSetCursorScreenPosition(int x, int y);
    void MoveCursorToPosition(int x, int y, float speed, bool wait, CCb* cb);
};
#define CB ((char*)this)
#pragma code_seg(".text$005C4F20")
void cGZWinCommandSystemSupport::MoveCursorToPosition(int x, int y, float speed, bool wait, CCb* cb)
{
    float dist = 3.4028235e38f;
    if (speed < 4.0f) speed = 4.0f;
    cRZTimer* t = (cRZTimer*)(CB + 0x28);
    if (!t->IsTimerRunning()) t->Start();
    do {
        int cx = (*(CWin**)(CB + 0x20))->GetX();
        int cy = (*(CWin**)(CB + 0x20))->GetY();
        float step = (float)t->GetElapsedTime() * speed * 0.001f;
        if (step >= 2.0f) {
            t->Restart();
            int dx = x - cx;
            int dy = y - cy;
            dist = (float)sqrt((double)(dy * dy + dx * dx));
            if (step >= dist) break;
            float r = step / dist;
            x = (int)(dx * r + cx);
            y = (int)(dy * r + cy);
            LowLevelSetCursorScreenPosition(x, y);
        }
        if (!wait) {
            cb->Done(1);
            return;
        }
        t->Delay(50);
    } while (dist > 1.0f);
    LowLevelSetCursorScreenPosition(x, y);
    t->Stop();
}
#pragma code_seg()






