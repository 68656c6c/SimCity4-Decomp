#include "gzcom.h"
template <int N> struct Idx_00440220 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_00440220<N>) = 0; };
template <> struct Fill<0> {};

class cIView_00440220 : public cIGZUnknown
{
public:
    virtual void Unk0c_00440220() = 0;
    virtual void Enable(bool on) = 0;   // +0x10
};
class cITool_00440220 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0;
    virtual void SetMode(unsigned char m) = 0;   // +0x74
};
class cIApp_00440220 : public Fill<0xc4 / 4>
{
public:
    virtual cITool_00440220 *GetTool() = 0;   // +0xc4
};
class cIMgr_00440220 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
    virtual void Refresh() = 0;   // +0x34
};
extern cIApp_00440220 *gApp_00440220;   // 0x00B43CEC
extern cIMgr_00440220 *gMgr_00440220;   // 0x00B43D5C

struct cModeCtl_00440220
{
    bool End();
    char unknown_0x00[0x9c];
    bool active;                  // +0x9c
    char unknown_0x9d[3];
    int kind;                     // +0xa0
    char pad_0xa4[0xc4 - 0xa4];
    unsigned char savedMode;      // +0xc4
    unsigned char mode;           // +0xc5
    char pad_0xc6[0xdc - 0xc6];
    cIView_00440220 *view;                 // +0xdc
};

#pragma code_seg(".text$00440220")
bool cModeCtl_00440220::End()
{
    if (active)
    {
        cITool_00440220 *tool = gApp_00440220->GetTool();
        if (tool && mode != savedMode)
            tool->SetMode(mode);
        if (view)
        {
            view->Enable(true);
            if (view)
            {
                cIView_00440220 *v = view;
                view = 0;
                v->Release();
            }
        }
        if (!kind)
            return false;
        if (kind == 5 && gMgr_00440220)
            gMgr_00440220->Refresh();
        active = false;
    }
    return true;
}
#pragma code_seg()
