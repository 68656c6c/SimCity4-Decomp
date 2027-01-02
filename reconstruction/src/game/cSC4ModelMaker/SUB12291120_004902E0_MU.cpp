#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DModelInstance.h"
#include "cIS3DResModel.h"
#include "cISCPropertyHolder.h"
#include "cS3DTransform.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"
#include "SC4RenderPropertyDescriptions.h"
#include "SC4ViewUtilities.h"

class cS3DBoundingBox
{
public:
	cS3DBoundingBox() : low(1.0f, 1.0f, 1.0f), high(0.0f, 0.0f, 0.0f) {}   // empty

	cS3DVector3 low, high;
};

class cIS3DModelInstanceAnimated_004902E0   // from 0x007FEDE0; the names of the methods are guesses
{
public:
	virtual cIS3DModelInstance *AsModelInstance() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void SetView(int32_t zoom, int32_t rotation) = 0;   // +0x20
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void SetSpeed(float speed) = 0;   // +0x38
	virtual void vfn_0x3c() = 0;
	virtual void SetMode(int32_t mode) = 0;   // +0x40
};

extern cSC4RenderProperties *gRenderProperties;
enum { kRenderModelThreshold = 9 };

bool GetAnimatedModelFromResourceKey_004902E0(cGZPersistResourceKey &key, cIS3DModelInstanceAnimated_004902E0 **model);   // 0x007FEDE0
float *MaxElement_004902E0(float *first, float *last);   // 0x00466660, std::max_element

// Clears every property bit of the instance that is not in the mask.
// (this form, with both parameters by reference, was found by trial; only the copied vtable pointer at 0x00490641 supports it)
inline void KeepProperties(cIS3DModelInstance *const &instance, const short &mask)
{
	instance->SetProperties(instance->GetProperties() & mask);
}

#pragma code_seg(".text$004902E0")
cIS3DModelInstance *cSC4ModelMaker::AddModel(cISC4Occupant *occupant, const cGZPersistResourceKey &modelKey, int32_t, int32_t orientation, bool isFixed, const float *position, const float *offset)
{
	cIS3DModelInstance *instance = 0;
	uint32_t modelClass = cSC4ModelMakerUtility::GetOccupantModelClass(occupant);
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	cIS3DResModel *resource = 0;
	cGZPersistResourceKey key = modelKey;
	if (modelClass != 0 && (modelClass == 0xea123be1 || modelClass == 0xaa123bf9))
	{
		if (modelClass == 0xaa123bf9)
			isFixed = true;
		cIS3DModelInstanceAnimated_004902E0 *animated;
		if (GetAnimatedModelFromResourceKey_004902E0(key, &animated))
		{
			instance = animated->AsModelInstance();
			animated->SetView(newZoom, newRotation);
			animated->SetSpeed(0.01f);
			if (properties->HasProperty(0x6a9edd07))
			{
				uint8_t mode;
				cSCPropertyHelp::GetPropertyValue(properties, 0x6a9edd07, mode);
				animated->SetMode(mode);
			}
		}
		if (!instance)
		{
			key.type = 0x5ad0e817;
			key.group = 0xbadb57f1;
		}
	}
	if (!instance)
	{
		if (!resourceManager->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0) && (key.type != 0x5ad0e817 || key.group != 0xbadb57f1))
		{
			key.type = 0x5ad0e817;
			key.group = 0xbadb57f1;
			resourceManager->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0);
		}
		if (resource)
		{
			cS3DBoundingBox box;
			resource->GetModelBounds(box);
			cS3DVector3 size = box.high - box.low;
			float extent = *MaxElement_004902E0(&size.x, &size.x + 3) * viewUtilities->pixelsPerUnit;
			if (extent < gRenderProperties->floatProperties[kRenderModelThreshold].value.real)
			{
				resource->Release();
				return 0;
			}
			resource->GetModelInstance(0, &instance);
		}
		if (!instance && (!ignoresMissingModelData || properties->HasProperty(0x6a871b82)))
			instance = CreatePlaceHolderModelInstance(occupant, newZoom, newRotation, orientation, isFixed);
	}
	if (instance)
	{
		cS3DTransform transform;
		FindModelTransform(properties, isFixed, orientation, position, offset, &transform);
		instance->SetTransform(transform);
		if (occupant->IsFlagSet(0x10))
			KeepProperties(instance, 1);
		instance->SetOwner(occupant);
		cRZAutoRefCount<cISC43DPlaceableObject> models(occupant->GetOrCreatePlaceableObject());
		models->AddModel(instance);
		instance->Release();
	}
	if (resource)
		resource->Release();
	return instance;
}
#pragma code_seg()
