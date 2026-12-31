#ifndef SC4_CISC4COMPONENTEFFECT_H
#define SC4_CISC4COMPONENTEFFECT_H
// cISC4ComponentEffect: 9 slots, no QueryInterface (vtable 0x00AA0EA0). Names and order: work/gx/classtables/interfaces.tsv.
#include "gzcom.h"

struct cS3DTransform;

class cISC4ComponentEffect
{
public:
	virtual void Start(int32_t transition) = 0;
	virtual void Stop(int32_t transition) = 0;
	virtual bool IsStarted() const = 0;
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform) = 0;
	virtual void ApplyEffect(float time) = 0;
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount) = 0;
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

#endif
