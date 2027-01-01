#include <algorithm>
#include <math.h>
#include "SC4ViewUtilities.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cISTETerrain.h"
#include "cRZAutoRefCount.h"
#include "cS3DTransform.h"
#include "cS3DVector3.h"
#include "cSC4NetworkOccupant.h"

// codegen-only: __forceinline on the constructors and setters of cS3DMatrix3 and cS3DTransform, because the
// original expands them; with plain inline bodies cl left them all as calls (tested in the first version of this file).
__forceinline void SetRotation(cS3DMatrix3 &matrix, float angleX, float angleY, float angleZ)
{
	float cosX = (float)cos(angleX);
	float sinX = (float)sin(angleX);
	float cosY = (float)cos(angleY);
	float sinY = (float)sin(angleY);
	float cosZ = (float)cos(angleZ);
	float sinZ = (float)sin(angleZ);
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

__forceinline void MirrorX(cS3DTransform &transform)
{
	transform.rotation.rows[0] = -transform.rotation.rows[0];
	transform.changeFlags |= cS3DTransform::kRotated;
	++transform.changeCount;
}

extern cIGZPersistResourceManager *DAT_00b45254;
extern cISTETerrain *DAT_00b43cf4;
extern SC4ViewUtilities *DAT_00b43dd8;
float GetViewAngle_0061E8A0(int rotation);   // 0x007F6CB0, SC4ViewUtilities::GetObjectYRotationAngle() in the Mac builds
uint32_t GetModelInstanceID_0061E8A0(cISC4Occupant *occupant, int zoom, int rotation, int modelRotation, bool viewIndependent, uint32_t *, uint32_t *);   // 0x00497180, of cSC4ModelMakerUtility in the Mac builds

class cS3DModelInstanceRoot_0061E8A0
{
public:
	virtual void vfn_0x00();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x20 - 4];
};
class cSC4NetworkOccupantModelInstance_0061E8A0 : public cS3DModelInstanceRoot_0061E8A0, public virtual cIS3DModelInstance   // 0xe4 bytes
{
public:
	// declared here so that the class made with new below is not abstract
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZUnknown *GetOwner();
	virtual void SetOwner(cIGZUnknown *owner);
	virtual void *GetCustomData();
	virtual void SetCustomData(void *data);
	virtual void GetBounds(cS3DBoundingBox &box);
	virtual void GetWorldBounds(cS3DBoundingBox &box);
	virtual void GetTransform(cS3DTransform &transform);
	virtual void SetTransform(const cS3DTransform &transform);
	virtual bool Pick(cSC4PickContext *context);
	virtual int32_t Draw(SC4DrawContext *context, bool highlighted);
	virtual int16_t GetProperties();
	virtual void SetProperties(int16_t properties);
	virtual SC4DrawAttributes GetDrawAttributes() const;
	virtual void SetDrawAttributes(SC4DrawAttributes &attributes);
	virtual void GetSortValue(uint32_t &value) const;
	virtual cIS3DResModel *GetResModel() const;

	cSC4NetworkOccupantModelInstance_0061E8A0();                          // 0x00614A30
	void *operator new(size_t size);                             // 0x00801B00
	bool Init(cIGZUnknown *model, int lod);                      // 0x00614890
	void Prelight();                                             // 0x00614350
	// The name is ours, the Mac builds may call it Deform(). flip is uint8_t here and below because GetFlip() gives one in cISC4NetworkOccupant.h
	void DrapeOnPlanes(uint32_t rotation, uint8_t flip, const cS3DVector3 &planeA, const cS3DVector3 &planeB, const cS3DVector3 &origin, bool otherDiagonal);   // 0x00614A90
	void FlipAndLight(uint8_t flip);                             // 0x00616800
	void Clip(const cS3DVector3 *low, const cS3DVector3 *high, bool);   // 0x00618B00
	char pad_0x24[0xdc - 0x24];   // cl puts four bytes more behind it
};

#pragma code_seg(".text$0061E8A0")
void cSC4NetworkOccupantWithPreBuiltModel::GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **instances, int32_t capacity, int32_t *count)
{
	cSC4NetworkOccupant::GetModelInstances(zoom, rotation, instances, capacity, count);
	cISCResExemplar *exemplar = GetResExemplar();
	if (exemplar)
	{
		cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, 0);
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		bool viewIndependent = !properties->HasProperty(0x27812821);
		int modelRotation = GetRotation();
		key.instance = GetModelInstanceID_0061E8A0(static_cast<cISC4Occupant *>(this), zoom, rotation, modelRotation, viewIndependent, 0, 0);
		if (!key.instance)
			return;
		bool keepLighting = properties->HasProperty(0x6a845768);
		cIGZUnknown *resModel;
		if (DAT_00b45254->GetResource(key, 0x9ad0e7e3, (void **)&resModel, 0, 0))
		{
			cRZAutoRefCount<cSC4NetworkOccupantModelInstance_0061E8A0> instance(new cSC4NetworkOccupantModelInstance_0061E8A0);
			if (instance && instance->Init(resModel, 0))
			{
				cS3DTransform transform;
				instance->GetTransform(transform);
				cS3DVector3 position;
				GetPosition(&position);
				float angle = viewIndependent ? GetViewAngle_0061E8A0(modelRotation) : -DAT_00b43dd8->rotationAngle;
				SetRotation(transform, 0.0f, angle, 0.0f);
				if (GetFlip())
					MirrorX(transform);
				position.x += modelOffset[0];
				position.y += modelOffset[1];
				position.z += modelOffset[2];
				transform.SetPosition(position);
				instance->SetTransform(transform);
				if (HasNetworkFlag(0x40000))
				{
					cISTETerrain *terrain = DAT_00b43cf4;
					uint32_t x, z;
					GetOccupiedCell(x, z);
					float lowest;
					if (terrain->GetWaterSurfaceDisplayState())
					{
						float left = (float)(x * 16);
						float right = left + 16.0f;
						float top = (float)(z * 16);
						float bottom = top + 16.0f;
						// 0x007449B0, the water level at this corner of the cell
						float height0 = terrain->GetWaterLevel(left, top);
						float height1 = terrain->GetWaterLevel(right, top);
						float height2 = terrain->GetWaterLevel(right, bottom);
						float height3 = terrain->GetWaterLevel(left, bottom);
						lowest = std::min(std::min(height0, height1), std::min(height2, height3));
					}
					else
					{
						float height0 = terrain->GetAltitudeAtVertex(x, z);
						float height1 = terrain->GetAltitudeAtVertex(x + 1, z);
						float height2 = terrain->GetAltitudeAtVertex(x + 1, z + 1);
						float height3 = terrain->GetAltitudeAtVertex(x, z + 1);
						lowest = std::min(std::min(height0, height1), std::min(height2, height3));
					}
					cS3DVector3 low(-3.4028235e38f, lowest - position.y, -3.4028235e38f);
					cS3DVector3 high(3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
					instance->Clip(&low, &high, true);
					if (!keepLighting)
					{
						instance->Prelight();
						instance->FlipAndLight(GetFlip());
					}
				}
				else if (!keepLighting)
				{
					cS3DVector3 origin(0.0f, 0.0f, 0.0f);
					if (pathIDOverride)
					{
						// the original calls these three and does not use the results
						GetFlip();
						GetRotation();
						GetRotation();
						origin.x = -pathOffsetX;
						origin.z = -pathOffsetZ;
					}
					instance->Prelight();
					instance->DrapeOnPlanes(GetRotation(), GetFlip(), firstPlane, secondPlane, origin, HasNetworkFlag(kFlippedDiagonal));
					instance->FlipAndLight(GetFlip());
				}
				if (corners[0].alpha != 0xff)
				{
					SC4DrawAttributes attributes = instance->GetDrawAttributes();
					attributes.flags |= 2;
					attributes.opacity = corners[0].alpha * (1.0f / 255.0f);
					instance->SetDrawAttributes(attributes);
				}
				instance->SetOwner(static_cast<cISC4Occupant *>(this));
				instance->AddRef();
				instances[*count] = instance.p;
				++*count;
				OnModelCreated(instance.p);
				model = instance.p;
			}
			else
			{
				model = 0;
			}
			resModel->Release();
			resModel = 0;
		}
		if (supportModelID)
		{
			key.instance = supportModelID;
			if (DAT_00b45254->GetResource(key, 0x9ad0e7e3, (void **)&resModel, 0, 0))
			{
				cRZAutoRefCount<cSC4NetworkOccupantModelInstance_0061E8A0> instance(new cSC4NetworkOccupantModelInstance_0061E8A0);
				if (instance && instance->Init(resModel, 0))
				{
					cS3DTransform transform;
					instance->GetTransform(transform);
					cS3DVector3 position;
					GetPosition(&position);
					float angle = viewIndependent ? GetViewAngle_0061E8A0(modelRotation) : -DAT_00b43dd8->rotationAngle;
					SetRotation(transform, 0.0f, angle + supportAngle, 0.0f);
					if (GetFlip())
						MirrorX(transform);
					position.x += supportOffset.x + modelOffset[0];
					position.y += supportOffset.y + modelOffset[1];
					position.z += supportOffset.z + modelOffset[2];
					transform.SetPosition(position);
					instance->SetTransform(transform);
					if (!keepLighting)
					{
						instance->Prelight();
						instance->FlipAndLight(GetFlip());
					}
					instance->SetOwner(static_cast<cISC4Occupant *>(this));
					if (corners[0].alpha != 0xff)
					{
						SC4DrawAttributes attributes = instance->GetDrawAttributes();
						attributes.flags |= 2;
						attributes.opacity = corners[0].alpha * (1.0f / 255.0f);
						instance->SetDrawAttributes(attributes);
					}
					instance->AddRef();
					instances[*count] = instance.p;
					++*count;
					supportModel = instance.p;
				}
				else
				{
					supportModel = 0;
				}
				resModel->Release();
				resModel = 0;
			}
		}
	}
	if (zoom != lastZoom)
	{
		UpdateShadow(true);
		lastZoom = zoom;
	}
}
#pragma code_seg()
