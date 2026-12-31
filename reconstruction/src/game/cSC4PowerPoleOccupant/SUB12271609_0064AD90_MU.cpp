#include <math.h>
#pragma intrinsic(sin, cos)
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "gzcom.h"
#include "cIGZPersistResourceManager.h"
#include "cGZPersistResourceKey.h"
#include "cS3DTransform.h"

// Matrix and transform text as in 0x005EE800 (SetRotation as in the matched 0x0061E8A0). The vector constructor leaves its fields unset here:
// SetModelPosition_0064AD90 (0x0064AC70) of the same class passes such a vector to GetPosition without a store before it.
// codegen-only: __forceinline on the two constructors and the two SetRotation members, as in the matched 0x0061E8A0; each
// was compiled as a plain member in this file, and the result is then not exact.
__forceinline void SetRotation(cS3DMatrix3 &matrix, float angleX, float angleY, float angleZ)
{
	float cosX = cosf(angleX);
	float sinX = sinf(angleX);
	float cosY = cosf(angleY);
	float sinY = sinf(angleY);
	float cosZ = cosf(angleZ);
	float sinZ = sinf(angleZ);
	float sinYcosX = sinY * cosX;
	float sinYsinX = sinY * sinX;
	matrix.rows[0].Set(cosZ * cosY, -(sinZ * cosY), sinY);
	matrix.rows[1].Set(sinYsinX * cosZ + sinZ * cosX, cosZ * cosX - sinYsinX * sinZ, -(cosY * sinX));
	matrix.rows[2].Set(sinZ * sinX - sinYcosX * cosZ, sinYcosX * sinZ + cosZ * sinX, cosY * cosX);
}

__forceinline void SetRotation(cS3DTransform &transform, float angleX, float angleY, float angleZ)
{
	SetRotation(transform.rotation, angleX, angleY, angleZ);
	transform.changeFlags |= cS3DTransform::kRotated;
	++transform.changeCount;
}

class cISC4Occupant_0064AD90;
class cISC43DModel_0064AD90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0064AD90();
	virtual void SetOccupant(cISC4Occupant_0064AD90 *occupant);                      // +0x10
	virtual void vfn_0x14_0064AD90(); virtual void vfn_0x18_0064AD90(); virtual void vfn_0x1c_0064AD90(); virtual void vfn_0x20_0064AD90();
	virtual void GetTransform(cS3DTransform *transform);                    // +0x24
	virtual void SetTransform(const cS3DTransform *transform);              // +0x28
};

class cISC4ModelResource_0064AD90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0064AD90(); virtual void vfn_0x10_0064AD90();
	virtual void CreateInstance(int index, void **model);                   // +0x14
};

class cISCPropertyHolder_0064AD90;
class cISCResExemplar_0064AD90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0064AD90(); virtual void vfn_0x10_0064AD90(); virtual void vfn_0x14_0064AD90(); virtual void vfn_0x18_0064AD90();
	virtual cISCPropertyHolder_0064AD90 *AsISCPropertyHolder();                         // +0x1c
};

class cISC4Occupant_0064AD90 : public cIGZUnknown {
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:};
class cISCExemplarHolder_0064AD90
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0064AD90();
	virtual cISCResExemplar_0064AD90 *GetExemplar();                                 // +0x10
};

struct SC4ViewUtilities_0064AD90
{
	char pad_0x00[0x1c];
	float yaw;                                                              // +0x1c
};

extern cIGZPersistResourceManager *gResourceManager_00B46768_0064AD90;
extern SC4ViewUtilities_0064AD90 *gView_00B43DD8_0064AD90;
bool GetPropertyValue_0064AD90(cISCPropertyHolder_0064AD90 *holder, uint32_t id, cGZPersistResourceKey *key);
uint32_t GetModelInstanceID_0064AD90(cISC4Occupant_0064AD90 *occupant, int, int, int, int, int, int);

class cSC4PowerPoleOccupant_0064AD90
{
public:
	bool LoadModel();
	void SetModelPosition_0064AD90();                                                // 0x0064AC70

	char pad_0x00[8];
	cISC4Occupant_0064AD90 occupantBase;                                             // +0x08
	char pad_0x0c[0x18];
	cISCExemplarHolder_0064AD90 exemplarHolder;                                      // +0x24
	char pad_0x28[0xb8 - 0x28];
	int poleType;                                                           // +0xb8
	cRZAutoRefCount<cISC43DModel_0064AD90> model;                                    // +0xbc
	int modelRotation;                                                      // +0xc0
	int modelIndex;                                                         // +0xc4
};

#pragma code_seg(".text$0064AD90")
bool cSC4PowerPoleOccupant_0064AD90::LoadModel()
{
	cISCResExemplar_0064AD90 *exemplar = exemplarHolder.GetExemplar();
	if (exemplar)
	{
		cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, 0);
		cISCPropertyHolder_0064AD90 *holder = exemplar->AsISCPropertyHolder();
		GetPropertyValue_0064AD90(holder, 0x27812821, &key);
		int variant = 0;
		switch (poleType)
		{
		case 1:
		case 8:
			variant = 1;
			break;
		}
		key.instance = GetModelInstanceID_0064AD90(&occupantBase, modelIndex, modelRotation, variant, 0, 0, 0);
		if (gResourceManager_00B46768_0064AD90)
		{
			cISC4ModelResource_0064AD90 *resource;
			if (gResourceManager_00B46768_0064AD90->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0))
			{
				resource->CreateInstance(0, model.AsPPVoid());
				if (model)
				{
					SetModelPosition_0064AD90();
					model->SetOccupant(&occupantBase);
					SC4ViewUtilities_0064AD90 *view = gView_00B43DD8_0064AD90;
					cS3DTransform transform;
					model->GetTransform(&transform);
					SetRotation(transform, 0.0f, -view->yaw, 0.0f);
					model->SetTransform(&transform);
				}
				resource->Release();
			}
		}
	}
	return false;
}
#pragma code_seg()
