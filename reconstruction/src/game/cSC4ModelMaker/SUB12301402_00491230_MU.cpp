#include <math.h>
#include <vector>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sin, cos)
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
#define SLOT(n) virtual void vfn_##n();

// default fill value of an unset vector component
extern float gUnsetComponent_00B216F8_00491230;

struct cS3DVector2_00491230
{
	float x, y;
	cS3DVector2_00491230() : x(0.0f), y(0.0f) {}
	cS3DVector2_00491230(const cS3DVector2_00491230 &other) : x(other.x), y(other.y) {}
};
struct cS3DVector3_00491230
{
	float x, y, z;
	cS3DVector3_00491230() : x(gUnsetComponent_00B216F8_00491230), y(gUnsetComponent_00B216F8_00491230), z(gUnsetComponent_00B216F8_00491230) {}
	cS3DVector3_00491230(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00491230(const cS3DVector3_00491230 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_00491230 &operator=(const cS3DVector3_00491230 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_00491230 operator+(const cS3DVector3_00491230 &other) const { return cS3DVector3_00491230(x + other.x, y + other.y, z + other.z); }
	cS3DVector3_00491230 operator-(const cS3DVector3_00491230 &other) const { return cS3DVector3_00491230(x - other.x, y - other.y, z - other.z); }
	cS3DVector3_00491230 operator*(float factor) const { return cS3DVector3_00491230(x * factor, y * factor, z * factor); }
};
// An empty box: the minimum lies above the maximum.
struct cS3DBox_00491230
{
	cS3DVector3_00491230 minimum;
	cS3DVector3_00491230 maximum;
	cS3DBox_00491230() : minimum(1.0f, 1.0f, 1.0f), maximum(0.0f, 0.0f, 0.0f) {}
};

// codegen-only: __forceinline on the two constructors and the two RotateY functions; the original
// expands all four, as plain inline functions cl does not expand each of them.
struct cS3DMatrix3_00491230
{
	cS3DVector3_00491230 rows[3];
	__forceinline cS3DMatrix3_00491230() {}
	cS3DVector3_00491230 GetColumn(int i) const { return cS3DVector3_00491230((&rows[0].x)[i], (&rows[1].x)[i], (&rows[2].x)[i]); }
	void SetColumn(int i, const cS3DVector3_00491230 &column) { (&rows[0].x)[i] = column.x; (&rows[1].x)[i] = column.y; (&rows[2].x)[i] = column.z; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3_00491230(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3_00491230(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3_00491230(0.0f, 0.0f, 1.0f));
	}
	__forceinline void RotateY(float angle)
	{
		float c = (float)cos(angle);
		float s = (float)sin(angle);
		cS3DVector3_00491230 side = GetColumn(0);
		cS3DVector3_00491230 front = GetColumn(2);
		SetColumn(0, side * c - front * s);
		SetColumn(2, side * s + front * c);
	}
};
struct cS3DTransform_00491230
{
	uint8_t changeCount;
	uint8_t changeFlags;     // 1: moved, 2: scaled, 4: rotated
	cS3DMatrix3_00491230 rotation;    // +0x04
	cS3DVector3_00491230 position;    // +0x28
	float scale;             // +0x34
	__forceinline cS3DTransform_00491230()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position = cS3DVector3_00491230(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	__forceinline void RotateY(float angle)
	{
		rotation.RotateY(angle);
		changeFlags |= 4;
		++changeCount;
	}
};

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t type_, uint32_t group_, uint32_t instance_) : type(type_), group(group_), instance(instance_) {}
};
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISCPropertyHolder_00491230 : public cIGZUnknown
{
public:
	virtual bool HasProperty(uint32_t id);                       // +0x0c
};
class cIGZPersistResourceManager_00491230 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **object, uint32_t unknown, void *context);   // +0x0c
};
class cISC43DPlaceableObject_00491230
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void AddOverlay(int id);                              // +0x1c
};
class cISC4Occupant_00491230 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual cISCPropertyHolder_00491230 *AsPropertyHolder();              // +0x18
	virtual uint32_t GetType();                                  // +0x1c
	virtual void GetPosition(cS3DVector3_00491230 *position);             // +0x20
	virtual void vfn_0x24();
	virtual void GetBoundingBox(cS3DVector3_00491230 *minimum, cS3DVector3_00491230 *maximum);   // +0x28
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual cISC43DPlaceableObject_00491230 *GetPlaceableObject();                       // +0x4c
};
class cISC4BuildingOccupant_00491230 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual int GetOrientation();                          // +0x38
};
class cISC4PropOccupant_00491230 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual int GetOrientation();                              // +0x24
};
class cISC4FloraOccupant_00491230 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual int GetOrientation();                             // +0x30
};

struct cGDVertexBuffer_00491230
{
	void *data;
	uint16_t field_0x04;
	uint16_t count;                                              // +0x06
	const char *format;                                          // +0x08
};
struct cS3DMeshGeometry_00491230 { cGDVertexBuffer_00491230 *vertices; };
class cS3DTextureBinding_00491230
{
public:
	uint32_t AddRef();                                           // 0x004664A0
	int Release();                                               // 0x008090E0
};
struct cS3DMaterial_00491230
{
	char pad_0x00[0x0b];
	uint8_t textureCount;                                        // +0x0b
	char pad_0x0c[4];
	cS3DTextureBinding_00491230 *texture;                                         // +0x10
};
class cS3DMesh_00491230 : public cIGZUnknown
{
public:
	virtual uint32_t GetPartCount();                             // +0x0c
	virtual cS3DMeshGeometry_00491230 *GetGeometry(uint32_t part);        // +0x10
	virtual void vfn_0x14();
	virtual cS3DMaterial_00491230 *GetMaterial(uint32_t part);            // +0x18
};
class cS3DModel_00491230 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void GetMesh(int index, void **mesh);                // +0x18
	virtual void GetBoundingBox(cS3DBox_00491230 *bounds);                     // +0x1c
};

class cISTEOverlayManager_00491230
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual int AddShadow(cS3DTextureBinding_00491230 *texture, uint32_t vertexCount, const cS3DVector3_00491230 *positions, const cS3DVector2_00491230 *uvs, const cS3DBox_00491230 *bounds, const cS3DTransform_00491230 *transform);   // +0x2c
};
class cISTETerrainView_00491230
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual cISTEOverlayManager_00491230 *GetOverlayManager(int index);   // +0x48
};
#define SLOT4(a) SLOT(a##0) SLOT(a##4) SLOT(a##8) SLOT(a##c)
class cISTETerrain_00491230
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7)
	SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf)
	SLOT(0x100) SLOT(0x104)
	virtual cISTETerrainView_00491230 *GetView();                         // +0x108
};
struct cCameraControl_00491230 { char pad_0x00[0x154]; float scale; };    // +0x154

struct cPreferences_00491230 { char pad_0x00[0x1fc]; int shadowDetail; };          // +0x1fc
struct cRenderProperties_00491230 { char pad_0x00[0x134]; float minShadowHeight; };   // +0x134
struct cSC4AppGlobals_00491230
{
	char pad_0x00[0x18];
	cPreferences_00491230 *preferences;                                   // +0x18
	char pad_0x1c[8];
	cRenderProperties_00491230 *renderProperties;                         // +0x24
};
extern cSC4AppGlobals_00491230 *DAT_00b43cc4_00491230;

bool GetPropertyValue_00491230(cISCPropertyHolder_00491230 *properties, uint32_t id, bool *value);   // 0x005FD390
uint32_t GetModelInstanceID_00491230(cISC4Occupant_00491230 *occupant, int zoom, int rotation, int orientation, bool viewIndependent, uint32_t *type, uint32_t *group);   // 0x00497180
void TransformBox_00491230(const cS3DTransform_00491230 *transform, cS3DBox_00491230 *box);   // 0x007F8170
void GDGatherElements_00491230(uint32_t count, const char *format, void *target, const void *source, uint32_t element, uint32_t index);   // 0x008D0520

// The last parameter is never read (the usual way to tell older compilers the type). It is in the binary: the two
// calls that are not expanded push a fourth argument 0 and remove 0x10 bytes (00491307 to 0049131C, 0049137C to
// 00491391), and the function called, 0048FF50, never reads it. Other callers of 0048FF50 pass the same fourth 0.
template <class T> cRZAutoRefCount<T> QueryFor_00491230(cIGZUnknown *object, uint32_t iid, T * = 0)
{
	T *queried = 0;
	object->QueryInterface(iid, (void **)&queried);
	cRZAutoRefCount<T> result(queried);
	if (queried)
		queried->Release();
	return result;
}

class cSC4ModelMaker
{
public:
	bool CreateOccupantShadow(cISC4Occupant_00491230 *occupant, int zoom, int rotation);
	void FindModelTransform(cISCPropertyHolder_00491230 *properties, bool viewIndependent, int orientation, const cS3DVector3_00491230 &position, const cS3DVector3_00491230 *offset, cS3DTransform_00491230 &transform);   // 0x0048FA40

	char pad_0x00[0x10];
	cIGZPersistResourceManager_00491230 *mResourceManager;                // +0x10
	char pad_0x14[4];
	cCameraControl_00491230 *mCameraControl;                              // +0x18
	char pad_0x1c[0x70 - 0x1c];
	cISTETerrain_00491230 *mTerrain;                                      // +0x70
};

#pragma code_seg(".text$00491230")
// Finds the shadow model of a building, prop, plant or network occupant, places it like the occupant and adds the
// texture of each of its parts to the terrain as a shadow overlay.
bool cSC4ModelMaker::CreateOccupantShadow(cISC4Occupant_00491230 *occupant, int zoom, int rotation)
{
	cISCPropertyHolder_00491230 *properties = occupant->AsPropertyHolder();
	if (!properties)
		return false;
	bool noShadow;
	if (GetPropertyValue_00491230(properties, 0x029244db, &noShadow) && noShadow)
		return false;

	// codegen-only: the body of QueryFor written out for the building; the call gives other code
	cISC4BuildingOccupant_00491230 *queriedBuilding = 0;
	occupant->QueryInterface(0x87dda3a9, (void **)&queriedBuilding);
	cRZAutoRefCount<cISC4BuildingOccupant_00491230> building(queriedBuilding);
	if (queriedBuilding)
		queriedBuilding->Release();
	int orientation;
	bool found = false;
	if (building)
	{
		orientation = building->GetOrientation();
		bool noBuildingShadow = false;
		if (GetPropertyValue_00491230(properties, 0xea3209f9, &noBuildingShadow) && noBuildingShadow)
			return false;
		found = true;
	}
	if (!found)
	{
		cRZAutoRefCount<cISC4PropOccupant_00491230> prop = QueryFor_00491230<cISC4PropOccupant_00491230>(occupant, 0xe9793a65);
		if (prop)
		{
			if (DAT_00b43cc4_00491230->preferences->shadowDetail < 3)
				return false;
			bool castsShadow;
			if (!GetPropertyValue_00491230(properties, 0x8a5e5db8, &castsShadow) || !castsShadow)
				return false;
			orientation = prop->GetOrientation();
			found = true;
		}
	}
	if (!found)
	{
		cRZAutoRefCount<cISC4FloraOccupant_00491230> flora = QueryFor_00491230<cISC4FloraOccupant_00491230>(occupant, 0xc83dd057);
		if (flora)
		{
			orientation = flora->GetOrientation();
			found = true;
		}
	}
	if (!found)
	{
		orientation = 0;
		found = occupant->GetType() == 0x2890d4de;   // network occupants
	}
	if (!found)
		return false;

	bool viewIndependent = properties->HasProperty(0xe83a081d);
	int shadowRotation = (rotation + 1) % 4;
	int modelZoom = zoom;
	cRZAutoRefCount<cS3DMesh_00491230> mesh;
	bool allowMultipart = DAT_00b43cc4_00491230->preferences->shadowDetail >= 4;
	cS3DBox_00491230 modelBounds;
	for (; modelZoom >= 0; --modelZoom)
	{
		cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, 0);
		key.instance = GetModelInstanceID_00491230(occupant, modelZoom, shadowRotation, orientation, viewIndependent, &key.type, &key.group);
		if (key.instance != 0)
		{
			cRZAutoRefCount<cS3DModel_00491230> model;
			if (!mResourceManager->GetResource(key, 0x9ad0e7e3, model.AsPPVoid(), 0, 0))
				continue;
			model->GetMesh(0, mesh.AsPPVoid());
			if (mesh && mesh->GetPartCount() != 0 && (allowMultipart || mesh->GetPartCount() == 1))
			{
				model->GetBoundingBox(&modelBounds);
				if ((modelBounds.maximum.y - modelBounds.minimum.y) * mCameraControl->scale < DAT_00b43cc4_00491230->renderProperties->minShadowHeight)
					return false;
				break;
			}
		}
	}
	if (modelZoom < 0)
		return false;

	cS3DTransform_00491230 transform;
	cS3DVector3_00491230 position;
	occupant->GetPosition(&position);
	FindModelTransform(properties, viewIndependent, orientation, position, 0, transform);
	transform.RotateY(-1.5707964f);
	cS3DBox_00491230 worldBounds = modelBounds;
	TransformBox_00491230(&transform, &worldBounds);

	for (uint32_t part = 0; part < mesh->GetPartCount(); ++part)
	{
		cS3DMeshGeometry_00491230 *geometry = mesh->GetGeometry(part);
		cS3DMaterial_00491230 *material = mesh->GetMaterial(part);
		if (material->textureCount >= 1 && geometry->vertices->count >= 3)
		{
			uint32_t vertexCount = geometry->vertices->count;
			std::vector<cS3DVector3_00491230> positions(vertexCount);
			std::vector<cS3DVector2_00491230> uvs(vertexCount);
			GDGatherElements_00491230(vertexCount, geometry->vertices->format, &positions[0], geometry->vertices->data, 0, 0);
			GDGatherElements_00491230(vertexCount, geometry->vertices->format, &uvs[0], geometry->vertices->data, 7, 0);
			cRZAutoRefCount<cS3DTextureBinding_00491230> texture = material->texture;
			cISTETerrainView_00491230 *terrainView = mTerrain->GetView();
			if (terrainView)
			{
				cISTEOverlayManager_00491230 *overlayManager = terrainView->GetOverlayManager(0);
				if (overlayManager)
				{
					cS3DBox_00491230 occupantBounds;
					occupant->GetBoundingBox(&occupantBounds.minimum, &occupantBounds.maximum);
					int shadow;   // the binary chooses the box after it has pushed the transform: one call per arm
					if (DAT_00b43cc4_00491230->preferences->shadowDetail >= 5)
						shadow = overlayManager->AddShadow(texture, vertexCount, &positions[0], &uvs[0], &worldBounds, &transform);
					else
						shadow = overlayManager->AddShadow(texture, vertexCount, &positions[0], &uvs[0], &occupantBounds, &transform);
					if (shadow != -1)
						occupant->GetPlaceableObject()->AddOverlay(shadow);
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
