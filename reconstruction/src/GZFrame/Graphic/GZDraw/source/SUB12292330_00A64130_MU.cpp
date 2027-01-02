// Small methods of the hardware drawing context (vtable 0x00AEFDE0; the same functions serve the class with vtable 0x00ADB500).
#include <stddef.h>
class cGZDrawContextRenderToHardware_00A64130
{
public:
    virtual void vfn_0x00();
    virtual void vfn_0x04();
    virtual void vfn_0x08();
    virtual void vfn_0x0c();
    virtual void vfn_0x10();                    // calls vfn_0x64
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetTextureFlag(bool enable);   // slot 0x24
    virtual void SetFlag_0x3c(bool enable);     // slot 0x28
    virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void DisableBltTiling();            // slot 0x38
    virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Invalidate();                  // slot 0x44
    virtual void vfn_0x48();
    virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual void vfn_0x58();
    virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void vfn_0x64();

    char pad_0x04[0x39 - 0x04];
    bool textureFlag;
    bool alphaBlend, highBlend;
    bool flag_0x3c;
    bool stateDirty;
    bool transformDirty;
    char pad_0x3f[0x50 - 0x3f];
    bool tiling;
};
typedef char CheckTilingOffset[offsetof(cGZDrawContextRenderToHardware_00A64130, tiling) == 0x50 ? 1 : -1];

#pragma code_seg(".text$00A64130")
void cGZDrawContextRenderToHardware_00A64130::vfn_0x10()
{
    vfn_0x64();
}
#pragma code_seg(".text$00A64170")
void cGZDrawContextRenderToHardware_00A64130::DisableBltTiling()
{
    tiling = false;
}
#pragma code_seg(".text$00A64270")
void cGZDrawContextRenderToHardware_00A64130::SetTextureFlag(bool enable)
{
    textureFlag = enable;
    stateDirty = true;
}
#pragma code_seg(".text$00A64280")
void cGZDrawContextRenderToHardware_00A64130::SetFlag_0x3c(bool enable)
{
    flag_0x3c = enable;
}
#pragma code_seg(".text$00A64290")
void cGZDrawContextRenderToHardware_00A64130::Invalidate()
{
    stateDirty = true;
    transformDirty = true;
}
#pragma code_seg()
