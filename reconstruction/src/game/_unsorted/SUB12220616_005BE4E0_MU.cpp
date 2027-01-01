#include "cS3DTransform.h"

__forceinline cS3DVector3 Apply(const cS3DTransform &transform, const cS3DVector3 &p)
{
	return transform.position + (transform.rotation * p) * transform.scale;
}
class cEffect_00AA1118_005BE4E0
{
public:
    virtual void Start();
    virtual void Stop_005BE4E0();
    virtual bool IsStarted_005BE4E0();
    virtual void SetTransforms(const cS3DTransform &local, const cS3DTransform &parent);
    char pad_0x4[0xc];    // TODO(layout): secondary vptr at +4
    cS3DVector3 position;   // +0x10
};
#pragma code_seg(".text$005BE4E0")
void cEffect_00AA1118_005BE4E0::SetTransforms(const cS3DTransform &local, const cS3DTransform &parent)
{
    cS3DTransform world_005BE4E0(parent);
    if (local.changeFlags)
    {
        if (world_005BE4E0.changeFlags)
        {
            world_005BE4E0.position = Apply(world_005BE4E0, local.position);
        }
        else
        {
            world_005BE4E0.position = local.position;
        }
    }
    position = world_005BE4E0.position;
}
#pragma code_seg()
