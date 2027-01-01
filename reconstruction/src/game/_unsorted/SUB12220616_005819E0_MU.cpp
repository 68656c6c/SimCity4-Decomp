#include "cS3DTransform.h"

__forceinline cS3DVector3 Apply(const cS3DTransform &transform, const cS3DVector3 &p)
{
	return transform.position + (transform.rotation * p) * transform.scale;
}
class cSC4CameraEffect_005819E0
{
public:
    virtual void Start();
    virtual void Stop_005819E0();
    virtual bool IsStarted_005819E0();
    virtual void SetTransforms(const cS3DTransform &local, const cS3DTransform &parent);
    char pad_0x4[0x10];   // TODO(layout): secondary vptrs at +4 and +8
    cS3DVector3 position;   // +0x14
};
#pragma code_seg(".text$005819E0")
void cSC4CameraEffect_005819E0::SetTransforms(const cS3DTransform &local, const cS3DTransform &parent)
{
    cS3DTransform world_005819E0(parent);
    if (local.changeFlags)
    {
        if (world_005819E0.changeFlags)
        {
            world_005819E0.position = Apply(world_005819E0, local.position);
        }
        else
        {
            world_005819E0.position = local.position;
        }
    }
    position = world_005819E0.position;
}
#pragma code_seg()
