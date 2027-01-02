#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DResModel.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4FloraOccupant.h"
#include "cISC4PropOccupant.h"
#include "cISCPropertyHolder.h"
#include "cISTEOverlayManager.h"
#include "cISTETerrain.h"
#include "cISTETerrainView.h"
#include "cS3DBox3.h"
#include "cS3DTransform.h"
#include "cS3DVector2.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"
#include "SC4RenderPropertyDescriptions.h"
#include "SC4ViewUtilities.h"

extern float DAT_00b216f8_00491230;   // fill value of a vector component that is not set
extern cSC4RenderProperties *gRenderProperties;
enum { kShadowQuality = 12 };        // of the whole numbers
enum { kShadowModelThreshold = 7 };   // of the fractions

struct cGDVertexBuffer_00491230
{
	void *data;
	uint16_t field_0x04;
	uint16_t count;       // +0x06
	const char *format;   // +0x08
};

struct cS3DMeshGeometry_00491230 { cGDVertexBuffer_00491230 *vertices; };

struct cS3DMaterial_00491230
{
	char pad_0x00[0x0b];
	uint8_t textureCount;          // +0x0B
	char pad_0x0c[4];
	cS3DTextureBinding *texture;   // +0x10
};

class cIS3DMeshAndMaterial : public cIGZUnknown
{
public:
	virtual uint32_t GetPartCount() = 0;   // slot 3
	virtual cS3DMeshGeometry_00491230 *GetGeometry(uint32_t part) = 0;
	virtual void vfn_0x14() = 0;
	virtual cS3DMaterial_00491230 *GetMaterial(uint32_t part) = 0;
};

void TransformBox_00491230(const cS3DTransform *transform, cS3DBox3 *box);   // 0x007F8170
void GDGatherElements_00491230(uint32_t count, const char *format, void *target, const void *source, uint32_t element, uint32_t index);   // 0x008D0520

// The last parameter is never read (the usual way to tell older compilers the type). It is in the binary: the two
// calls that are not expanded push a fourth argument 0 and remove 0x10 bytes (00491307 to 0049131C, 0049137C to
// 00491391), and the function called, 0048FF50, never reads it. Other callers of 0048FF50 pass the same fourth 0.
template <class T> cRZAutoRefCount<T> QueryFor(cIGZUnknown *object, uint32_t iid, T * = 0)
{
	T *queried = 0;
	object->QueryInterface(iid, (void **)&queried);
	cRZAutoRefCount<T> result(queried);
	if (queried)
		queried->Release();
	return result;
}

// Finds the shadow model of a building, prop, plant or power pole, places it like the occupant and adds the
// texture of each of its parts to the terrain as a shadow overlay.
#pragma code_seg(".text$00491230")
bool cSC4ModelMaker::CreateOccupantShadow(cISC4Occupant *occupant, int32_t zoom, int32_t rotation)
{
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	if (!properties)
		return false;
	bool noShadow;
	if (cSCPropertyHelp::GetPropertyValue(properties, 0x029244db, noShadow) && noShadow)
		return false;

	// codegen-only: the body of QueryFor written out for the building; the call gives other code
	cISC4BuildingOccupant *queriedBuilding = 0;
	occupant->QueryInterface(0x87dda3a9, (void **)&queriedBuilding);
	cRZAutoRefCount<cISC4BuildingOccupant> building(queriedBuilding);
	if (queriedBuilding)
		queriedBuilding->Release();
	int orientation;
	bool found = false;
	if (building)
	{
		orientation = building->GetOrientation();
		bool noBuildingShadow = false;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0xea3209f9, noBuildingShadow) && noBuildingShadow)
			return false;
		found = true;
	}
	if (!found)
	{
		cRZAutoRefCount<cISC4PropOccupant> prop = QueryFor<cISC4PropOccupant>(occupant, 0xe9793a65);
		if (prop)
		{
			if (gRenderProperties->intProperties[kShadowQuality].value.integer < 3)
				return false;
			bool castsShadow;
			if (!cSCPropertyHelp::GetPropertyValue(properties, 0x8a5e5db8, castsShadow) || !castsShadow)
				return false;
			orientation = prop->GetOrientation();
			found = true;
		}
	}
	if (!found)
	{
		cRZAutoRefCount<cISC4FloraOccupant> flora = QueryFor<cISC4FloraOccupant>(occupant, 0xc83dd057);
		if (flora)
		{
			orientation = flora->GetOrientation();
			found = true;
		}
	}
	if (!found)
	{
		orientation = 0;
		found = occupant->GetType() == 0x2890d4de;   // power poles
	}
	if (!found)
		return false;

	bool isFixed = properties->HasProperty(0xe83a081d);
	int shadowRotation = (rotation + 1) % 4;
	int modelZoom = zoom;
	cRZAutoRefCount<cIS3DMeshAndMaterial> mesh;
	bool allowMultipart = gRenderProperties->intProperties[kShadowQuality].value.integer >= 4;
	cS3DBox3 modelBounds;
	for (; modelZoom >= 0; --modelZoom)
	{
		cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, 0);
		key.instance = cSC4ModelMakerUtility::GetModelInstanceID(occupant, modelZoom, shadowRotation, orientation, isFixed, &key.type, &key.group);
		if (key.instance != 0)
		{
			cRZAutoRefCount<cIS3DResModel> model;
			if (!resourceManager->GetResource(key, 0x9ad0e7e3, model.AsPPVoid(), 0, 0))
				continue;
			model->GetMeshAndMaterial(0, (cIS3DMeshAndMaterial **)mesh.AsPPVoid());
			if (mesh && mesh->GetPartCount() != 0 && (allowMultipart || mesh->GetPartCount() == 1))
			{
				model->GetModelBounds((cS3DBoundingBox &)modelBounds);
				if ((modelBounds.max.y - modelBounds.min.y) * viewUtilities->pixelsPerUnit < gRenderProperties->floatProperties[kShadowModelThreshold].value.real)
					return false;
				break;
			}
		}
	}
	if (modelZoom < 0)
		return false;

	cS3DTransform transform;
	cS3DVector3 position(DAT_00b216f8_00491230);
	occupant->GetPosition(&position);
	FindModelTransform(properties, isFixed, orientation, &position.x, 0, &transform);
	transform.rotation.RotateY(-1.5707964f);
	transform.changeFlags |= cS3DTransform::kRotated;
	++transform.changeCount;
	cS3DBox3 worldBounds = modelBounds;
	TransformBox_00491230(&transform, &worldBounds);

	for (uint32_t part = 0; part < mesh->GetPartCount(); ++part)
	{
		cS3DMeshGeometry_00491230 *geometry = mesh->GetGeometry(part);
		cS3DMaterial_00491230 *material = mesh->GetMaterial(part);
		if (material->textureCount >= 1 && geometry->vertices->count >= 3)
		{
			uint32_t vertexCount = geometry->vertices->count;
			std::vector<cS3DVector3> positions(vertexCount);
			std::vector<cS3DVector2> uvs(vertexCount);
			GDGatherElements_00491230(vertexCount, geometry->vertices->format, &positions[0], geometry->vertices->data, 0, 0);
			GDGatherElements_00491230(vertexCount, geometry->vertices->format, &uvs[0], geometry->vertices->data, 7, 0);
			cRZAutoRefCount<cS3DTextureBinding> texture = material->texture;
			cISTETerrainView *terrainView = terrain->GetView();
			if (terrainView)
			{
				cISTEOverlayManager *overlayManager = terrainView->GetOverlayManager(0);
				if (overlayManager)
				{
					cS3DBox3 occupantBounds;
					occupant->GetBoundingBox(&occupantBounds.min, &occupantBounds.max);
					uint32_t shadow;   // the binary chooses the box after it has pushed the transform: one call per arm
					if (gRenderProperties->intProperties[kShadowQuality].value.integer >= 5)
						shadow = overlayManager->AddShadow(texture, vertexCount, &positions[0], &uvs[0], (cS3DBoundingBox &)worldBounds, transform);
					else
						shadow = overlayManager->AddShadow(texture, vertexCount, &positions[0], &uvs[0], (cS3DBoundingBox &)occupantBounds, transform);
					if (shadow != -1)
						occupant->GetPlaceableObject()->AddOverlay(shadow);
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
