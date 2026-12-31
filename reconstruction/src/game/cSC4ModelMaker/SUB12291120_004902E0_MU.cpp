#include "cISCPropertyHolder.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DResModel.h"
struct cS3DBoundingBox
{
	cS3DVector3 low, high;
	cS3DBoundingBox() : low(1.0f, 1.0f, 1.0f), high(0.0f, 0.0f, 0.0f) {}    // empty
};
struct cS3DTransform_004902E0
{
	uint8_t serial;           // +0x00, change counter
	uint8_t flags;            // +0x01
	float rotation[3][3];     // +0x04
	cS3DVector3 position;     // +0x28
	float scale;              // +0x34
	cS3DTransform_004902E0()
	{
		rotation[0][0] = 1.0f; rotation[1][0] = 0.0f; rotation[2][0] = 0.0f;
		rotation[0][1] = 0.0f; rotation[1][1] = 1.0f; rotation[2][1] = 0.0f;
		rotation[0][2] = 0.0f; rotation[1][2] = 0.0f; rotation[2][2] = 1.0f;
		scale = 1.0f;
		position.x = 0.0f; position.y = 0.0f; position.z = 0.0f;
		flags = 0;
		serial = 0;
	}
};
class cISC4Occupant_004902E0;
class cIS3DModelInstance_004902E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void SetOwner(cISC4Occupant_004902E0 *occupant) = 0;   // +0x10
	virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void SetTransform(cS3DTransform_004902E0 *transform) = 0;   // +0x28
	virtual void vfn_0x2c() = 0; virtual void vfn_0x30() = 0;
	virtual short GetProperties() = 0;                // +0x34
	virtual void SetProperties(short properties) = 0;   // +0x38
};
class cIS3DModelInstanceAnimated_004902E0                              // from 0x007FEDE0; the method names are guesses
{
public:
	virtual cIS3DModelInstance_004902E0 *AsModelInstance() = 0;   // +0x00
	virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
	virtual void SetView(int zoom, int rotation) = 0; // +0x20
	virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0; virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void SetSpeed(float speed) = 0;           // +0x38
	virtual void vfn_0x3c() = 0;
	virtual void SetMode(int mode) = 0;               // +0x40
};
class cISCPropertyHolder_004902E0 : public cIGZUnknown
{
public:
	virtual bool HasProperty(uint32_t id) = 0;        // +0x0c
};
class cISC43DPlaceableObject_004902E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0;
	virtual void AddModel(cIS3DModelInstance_004902E0 *instance) = 0;   // +0x14
};
class cISC4Occupant_004902E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual cISCPropertyHolder_004902E0 *AsPropertyHolder() = 0;   // +0x18
	virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0; virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0; virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual cISC43DPlaceableObject_004902E0 *GetOrCreatePlaceableObject() = 0;   // +0x50
	virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0; virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0; virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0; virtual void vfn_0x7c() = 0;
	virtual bool IsFlagSet(uint32_t flag) = 0;        // +0x80
};
struct ModelSettings_004902E0 { char pad_0x000[0x154]; float modelScale; };
struct cSC4GlobalSettings_004902E0 { char pad_0x000[0x184]; float minimumModelSize; };
struct cSC4App_004902E0 { char pad_0x00[0x24]; cSC4GlobalSettings_004902E0 *settings; };
extern cSC4App_004902E0 *DAT_00b43cc4_004902E0;
uint32_t GetModelResourceType_004902E0(cISC4Occupant_004902E0 *occupant);                        // 0x00496950, the name is a guess
bool GetAnimatedModelFromResourceKey_004902E0(cGZPersistResourceKey &key, cIS3DModelInstanceAnimated_004902E0 **model); // 0x007FEDE0
bool GetUint8Property_004902E0(cISCPropertyHolder_004902E0 *holder, uint32_t id, uint8_t &value);   // 0x005FD3C0
float *MaxElement_004902E0(float *first, float *last);         // 0x00466660, std::max_element
class cSC4ModelMaker_004902E0
{
public:
	cIS3DModelInstance_004902E0 *AddModel(cISC4Occupant_004902E0 *occupant, const cGZPersistResourceKey &modelKey, int, int rotation, bool useRotation, const cS3DVector3 *position, const cS3DVector3 *offset);
	cIS3DModelInstance_004902E0 *CreatePlaceHolderModelInstance(cISC4Occupant_004902E0 *occupant, int zoom, int viewRotation, int rotation, bool isFixed);   // 0x0048F920
	void FindModelTransform(cISCPropertyHolder_004902E0 *properties, bool useRotation, int rotation, const cS3DVector3 *position, const cS3DVector3 *offset, cS3DTransform_004902E0 *transform);   // 0x0048FA40

	char pad_0x000[0x10];
	cIGZPersistResourceManager *resourceManager;      // +0x10
	char pad_0x014[4];
	ModelSettings_004902E0 *settings;                          // +0x18
	char pad_0x01c[0xc1 - 0x1c];
	bool showOnlyFlagged;                             // +0xc1, the name is a guess
	char pad_0x0c2[0x10c - 0xc2];
	int zoom;                                         // +0x10c
	int viewRotation;                                 // +0x110
};
// Clears every property bit of the instance that is not in the mask.
// (this form, with both parameters by reference, was found by trial; only the copied vtable pointer at 0x00490641 supports it)
inline void KeepProperties_004902E0(cIS3DModelInstance_004902E0 *const &instance, const short &mask)
{
	instance->SetProperties(instance->GetProperties() & mask);
}

#pragma code_seg(".text$004902E0")
cIS3DModelInstance_004902E0 *cSC4ModelMaker_004902E0::AddModel(cISC4Occupant_004902E0 *occupant, const cGZPersistResourceKey &modelKey, int, int rotation, bool useRotation, const cS3DVector3 *position, const cS3DVector3 *offset)
{
	cIS3DModelInstance_004902E0 *instance = 0;
	uint32_t type = GetModelResourceType_004902E0(occupant);
	cISCPropertyHolder_004902E0 *properties = occupant->AsPropertyHolder();
	cIS3DResModel *resource = 0;
	cGZPersistResourceKey key = modelKey;
	if (type != 0 && (type == 0xea123be1 || type == 0xaa123bf9))
	{
		if (type == 0xaa123bf9)
			useRotation = true;
		cIS3DModelInstanceAnimated_004902E0 *animated;
		if (GetAnimatedModelFromResourceKey_004902E0(key, &animated))
		{
			instance = animated->AsModelInstance();
			animated->SetView(zoom, viewRotation);
			animated->SetSpeed(0.01f);
			if (properties->HasProperty(0x6a9edd07))
			{
				uint8_t mode;
				GetUint8Property_004902E0(properties, 0x6a9edd07, mode);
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
			if (*MaxElement_004902E0(&size.x, &size.x + 3) * settings->modelScale < DAT_00b43cc4_004902E0->settings->minimumModelSize)
			{
				resource->Release();
				return 0;
			}
			resource->GetModelInstance(0, reinterpret_cast<cIS3DModelInstance **>(&instance));
		}
		if (!instance && (!showOnlyFlagged || properties->HasProperty(0x6a871b82)))
			instance = CreatePlaceHolderModelInstance(occupant, zoom, viewRotation, rotation, useRotation);
	}
	if (instance)
	{
		cS3DTransform_004902E0 transform;
		FindModelTransform(properties, useRotation, rotation, position, offset, &transform);
		instance->SetTransform(&transform);
		if (occupant->IsFlagSet(0x10))
			KeepProperties_004902E0(instance, 1);
		instance->SetOwner(occupant);
		cRZAutoRefCount<cISC43DPlaceableObject_004902E0> placeable(occupant->GetOrCreatePlaceableObject());
		placeable->AddModel(instance);
		instance->Release();
	}
	if (resource)
		resource->Release();
	return instance;
}
#pragma code_seg()
