#include "cIS3DModelInstance.h"
#include "cISCPropertyHolder.h"
#include "cSC4ModelMaker.h"

#include <math.h>
#pragma intrinsic(sin, cos)

// cS3DTransform of cS3DTransform.h with other inline functions: with those of the header two instructions before the loop come out in another order.
struct cS3DMatrix3_00495430
{
	float m[3][3];
	void SetIdentity()
	{
		m[0][0] = 1.0f;
		m[1][0] = 0.0f;
		m[2][0] = 0.0f;
		m[0][1] = 0.0f;
		m[1][1] = 1.0f;
		m[2][1] = 0.0f;
		m[0][2] = 0.0f;
		m[1][2] = 0.0f;
		m[2][2] = 1.0f;
	}
	// codegen-only: forced (tested: as a plain member cl calls it, rel 0.298)
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		float cosX = cosf(angleX);
		float sinX = sinf(angleX);
		float cosY = cosf(angleY);
		float sinY = sinf(angleY);
		float cosZ = cosf(angleZ);
		float sinZ = sinf(angleZ);
		float cosXsinY = cosX * sinY;
		float sinXsinY = sinX * sinY;
		m[0][0] = cosZ * cosY;
		m[0][1] = -(sinZ * cosY);
		m[0][2] = sinY;
		m[1][0] = cosZ * sinXsinY + sinZ * cosX;
		m[1][1] = cosZ * cosX - sinXsinY * sinZ;
		m[1][2] = -(cosY * sinX);
		m[2][0] = sinZ * sinX - cosXsinY * cosZ;
		m[2][1] = cosXsinY * sinZ + cosZ * sinX;
		m[2][2] = cosY * cosX;
	}
};

struct cS3DTransform_00495430
{
	uint8_t serial;
	uint8_t flags;
	cS3DMatrix3_00495430 rotation;                       // +0x04
	float translation[3];                    // +0x28
	float scale;                             // +0x34

	void Reset()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		translation[0] = 0.0f;
		translation[1] = 0.0f;
		translation[2] = 0.0f;
		flags = 0;
		serial = 0;
	}
	// codegen-only: forced (tested: as a plain member cl calls it, rel 0.298)
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		rotation.SetRotation(angleX, angleY, angleZ);
		flags |= 4;
		++serial;
	}
};

#pragma code_seg(".text$00495430")
void cSC4ModelMaker::LoadOccupantModelsForZoomAndRotation(cISC4Occupant *occupant, int32_t zoom, int32_t rotation)
{
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	uint32_t zoomFlag = 1 << zoom;
	uint32_t rotationFlag = 1 << rotation;
	uint32_t zoomLevels = 0;
	uint32_t rotations = 0;
	cRZAutoRefCount<cISC43DPlaceableObject> models(occupant->GetPlaceableObject());
	if (models)
	{
		zoomLevels = models->GetZoomLevelsCreatedFor();
		rotations = models->GetRotationsCreatedFor();
		if ((zoomLevels & zoomFlag) && (rotationFlag & rotations))
			return;
	}
	uint32_t count = 0;
	uint32_t occupantType = occupant->GetType();
	if (models)
		count = models->GetModelCount();
	if (count == 0)
	{
		AddModels(occupant, zoom, rotation, occupantType, true);
		return;
	}
	if (cSC4ModelMakerUtility::GetOccupantModelClass(occupant) == 0xaa123bf9)
		return;
	bool isFixed = properties->HasProperty(0xe83a081d);
	int32_t createdZoom = GetZoomFromFlag(zoomLevels);
	int32_t createdRotation = GetRotationFromFlag(rotations);
	std::vector<unsigned long> oldInstances(4);
	std::vector<unsigned long> newInstances(4);
	uint32_t state;
	int32_t orientation;
	cSC4ModelMakerUtility::GetOccupantOrientationAndState(occupant, state, orientation);
	cSC4ModelMakerUtility::GetAllModelInstanceIDs(newInstances, 0, occupant, zoom, rotation, orientation, isFixed, state, 0, 0);
	if (createdZoom != 5 && createdRotation != 4)
		cSC4ModelMakerUtility::GetAllModelInstanceIDs(oldInstances, 0, occupant, createdZoom, createdRotation, orientation, isFixed, state, 0, 0);
	bool isChanged = oldInstances != newInstances;   // 0x0048FFA0
	if (!isChanged && createdRotation != rotation && properties->GetProperty(0x4835c6a6))
		isChanged = true;
	if (isChanged)
	{
		RemoveModels(occupant, occupantType);
		AddModels(occupant, zoom, rotation, occupantType, true);
	}
	else if (!isFixed && createdRotation != rotation)
	{
		SC4ModelArray array;
		cIS3DModelInstance **instances = array.New(count);
		models->GetModels(instances, count);
		for (uint32_t i = 0; i < count; ++i)
		{
			cIS3DModelInstance *instance = instances[i];
			cS3DTransform_00495430 transform;
			transform.Reset();
			instance->GetTransform((cS3DTransform &)transform);
			transform.SetRotation(0.0f, -viewAngle, 0.0f);
			instance->SetTransform((cS3DTransform &)transform);
		}
		models->SetZoomLevelsCreatedFor(zoomFlag);
		models->SetRotationsCreatedFor(rotationFlag);
		return;
	}
}
#pragma code_seg()
