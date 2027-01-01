#include "cSC4View3DWin.h"

void *__cdecl G20NewArray_007E5BB0(unsigned size);   // 0x005E55E0
class cSC4ProgressScreen   // only what is used here
{
public:
    cSC4ProgressScreen(const cRZRect &area, bool flag);   // 0x00776F90
    void *operator new(unsigned size) { return G20NewArray_007E5BB0(size); }
    virtual void vfn_0x00();
    virtual unsigned AddRef();
    void Init();   // 0x007778D0
    char pad_0x4[0xc0 - 4];
};

#pragma code_seg(".text$007E5BB0")
void cSC4View3DWin::CreateProgressScreen(bool flag)
{
    progressScreen = new cSC4ProgressScreen(*GetArea(), flag);
    progressScreen->AddRef();
    progressScreen->Init();
}
#pragma code_seg()
