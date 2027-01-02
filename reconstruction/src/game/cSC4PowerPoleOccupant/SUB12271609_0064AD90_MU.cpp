#include <math.h>
#pragma intrinsic(sin, cos)
#include "SC4ViewUtilities.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DResModel.h"
#include "cISCResExemplar.h"
#include "cS3DTransform.h"
#include "cSC4PowerPoleOccupant.h"
#include "cSCPropertyHelp.h"

// The text of both as in 0x005EE800 and 0x0061E8A0. codegen-only: __forceinline; with a plain inline this function is not exact.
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

extern cIGZPersistResourceManager *gResourceManager_00B46768_0064AD90;   // spResMan in the Mac builds
extern SC4ViewUtilities *DAT_00B43DD8;
uint32_t GetModelInstanceID_0061E8A0(cISC4Occupant *occupant, int zoom, int rotation, int modelRotation, bool viewIndependent, uint32_t *, uint32_t *);   // 0x00497180, of cSC4ModelMakerUtility in the Mac builds

#pragma code_seg(".text$0064AD90")
bool cSC4PowerPoleOccupant::LoadModel()
{
	cISCResExemplar *resExemplar = GetResExemplar();
	if (resExemplar)
	{
		cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, 0);
		cISCPropertyHolder *holder = resExemplar->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(holder, 0x27812821, key);
		int variant = 0;
		switch (directions)
		{
		case 1:
		case 8:
			variant = 1;
			break;
		}
		key.instance = GetModelInstanceID_0061E8A0(static_cast<cISC4Occupant *>(this), zoom, rotation, variant, false, 0, 0);
		if (gResourceManager_00B46768_0064AD90)
		{
			cIS3DResModel *resource;
			if (gResourceManager_00B46768_0064AD90->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0))
			{
				resource->GetModelInstance(0, (cIS3DModelInstance **)model.AsPPVoid());
				if (model)
				{
					SetModelPosition();
					model->SetOwner(static_cast<cISC4Occupant *>(this));
					SC4ViewUtilities *view = DAT_00B43DD8;
					cS3DTransform modelTransform;
					model->GetTransform(modelTransform);
					SetRotation(modelTransform, 0.0f, -view->rotationAngle, 0.0f);
					model->SetTransform(modelTransform);
				}
				resource->Release();
			}
		}
	}
	return false;
}
#pragma code_seg()
