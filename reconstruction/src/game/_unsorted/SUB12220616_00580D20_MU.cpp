#include "cS3DTransform.h"

__forceinline cS3DVector3 Apply(const cS3DTransform &transform, const cS3DVector3 &p)
{
	return transform.position + (transform.rotation * p) * transform.scale;
}
class cPlaced_00580D20_00580D20   // TODO(layout): only the slot used here is known
{
public:
    virtual void vfn_0x00_00580D20();
    virtual void vfn_0x04_00580D20();
    virtual void vfn_0x08_00580D20();
    virtual void vfn_0x0c_00580D20();
    virtual void vfn_0x10_00580D20();
    virtual void vfn_0x14_00580D20();
    virtual void vfn_0x18_00580D20();
    virtual void vfn_0x1c_00580D20();
    virtual void vfn_0x20_00580D20();
    virtual void SetPosition(const cS3DVector3 &position);   // +0x24
};
class cOwner_00580D20_00580D20
{
public:
    virtual void vfn_0x00_00580D20();
    virtual void vfn_0x04_00580D20();
    virtual void vfn_0x08_00580D20();
    virtual void vfn_0x0c_00580D20();
    virtual void vfn_0x10_00580D20();
    virtual void vfn_0x14_00580D20();
    virtual void vfn_0x18_00580D20();
    virtual void vfn_0x1c_00580D20();
    virtual void vfn_0x20_00580D20();
    virtual void vfn_0x24_00580D20();
    virtual void vfn_0x28_00580D20();
    virtual void vfn_0x2c_00580D20();
    virtual void vfn_0x30_00580D20();
    virtual void vfn_0x34_00580D20();
    virtual void vfn_0x38_00580D20();
    virtual void vfn_0x3c(cPlaced_00580D20_00580D20 *placed);   // +0x3c
};
class cApp_00580D20_00580D20
{
public:
    virtual void vfn_0x00_00580D20();
    virtual void vfn_0x04_00580D20();
    virtual void vfn_0x08_00580D20();
    virtual void vfn_0x0c_00580D20();
    virtual void vfn_0x10_00580D20();
    virtual void vfn_0x14_00580D20();
    virtual void vfn_0x18_00580D20();
    virtual void vfn_0x1c_00580D20();
    virtual void vfn_0x20_00580D20();
    virtual void vfn_0x24_00580D20();
    virtual void vfn_0x28_00580D20();
    virtual void vfn_0x2c_00580D20();
    virtual void vfn_0x30_00580D20();
    virtual void vfn_0x34_00580D20();
    virtual void vfn_0x38_00580D20();
    virtual void vfn_0x3c();
    virtual void vfn_0x40_00580D20();
    virtual void vfn_0x44_00580D20();
    virtual void vfn_0x48_00580D20();
    virtual void vfn_0x4c_00580D20();
    virtual void vfn_0x50_00580D20();
    virtual void vfn_0x54_00580D20();
    virtual void vfn_0x58_00580D20();
    virtual void vfn_0x5c_00580D20();
    virtual void vfn_0x60_00580D20();
    virtual void vfn_0x64_00580D20();
    virtual void vfn_0x68_00580D20();
    virtual void vfn_0x6c_00580D20();
    virtual void vfn_0x70_00580D20();
    virtual void vfn_0x74_00580D20();
    virtual void vfn_0x78_00580D20();
    virtual void vfn_0x7c_00580D20();
    virtual void vfn_0x80_00580D20();
    virtual void vfn_0x84_00580D20();
    virtual void vfn_0x88_00580D20();
    virtual void vfn_0x8c_00580D20();
    virtual void vfn_0x90_00580D20();
    virtual void vfn_0x94_00580D20();
    virtual void vfn_0x98_00580D20();
    virtual void vfn_0x9c_00580D20();
    virtual void vfn_0xa0_00580D20();
    virtual void vfn_0xa4_00580D20();
    virtual void vfn_0xa8_00580D20();
    virtual void vfn_0xac_00580D20();
    virtual void vfn_0xb0_00580D20();
    virtual void vfn_0xb4_00580D20();
    virtual void vfn_0xb8_00580D20();
    virtual cOwner_00580D20_00580D20 *vfn_0xbc();   // +0xbc
};
extern cApp_00580D20_00580D20 *DAT_00b43cec_00580D20;
class cEffect_00A9EC1C_00580D20
{
public:
    virtual void Start();
    virtual void Stop_00580D20();
    virtual bool IsStarted_00580D20();
    virtual void SetTransforms(const cS3DTransform &local, const cS3DTransform &parent);
    char pad_0x4[0xc];    // TODO(layout): secondary vptr at +4
    cS3DVector3 position;            // +0x10
    char pad_0x1c[8];
    cPlaced_00580D20_00580D20 *placed;   // +0x24
};
#pragma code_seg(".text$00580D20")
void cEffect_00A9EC1C_00580D20::SetTransforms(const cS3DTransform &local, const cS3DTransform &parent)
{
    cS3DTransform world_00580D20(parent);
    if (local.changeFlags)
    {
        if (world_00580D20.changeFlags)
        {
            world_00580D20.position = Apply(world_00580D20, local.position);
        }
        else
        {
            world_00580D20.position = local.position;
        }
    }
    position = world_00580D20.position;
    if (placed)
    {
        placed->SetPosition(position);
        DAT_00b43cec_00580D20->vfn_0xbc()->vfn_0x3c(placed);
    }
}
#pragma code_seg()
