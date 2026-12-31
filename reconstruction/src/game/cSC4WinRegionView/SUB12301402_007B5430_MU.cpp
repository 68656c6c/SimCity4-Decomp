// cSC4WinRegionView::UpdateCity: marks all tiles and cities of the region view for redrawing and builds the airport and
// seaport icons of one city again: a screen icon and a visual effect for each point of interest.
#include <vector>
#include <list>
typedef unsigned int uint32_t;
extern float gVectorInit_007B5430;                             // 0xB4E1D4
struct cS3DVector3_007B5430
{
	float m[3];
	cS3DVector3_007B5430() { m[0] = gVectorInit_007B5430; m[1] = gVectorInit_007B5430; m[2] = gVectorInit_007B5430; }
	cS3DVector3_007B5430(float x, float y, float z) { m[0] = x; m[1] = y; m[2] = z; }
	cS3DVector3_007B5430 &operator=(const cS3DVector3_007B5430 &other) { m[0] = other.m[0]; m[1] = other.m[1]; m[2] = other.m[2]; return *this; }
	void Set(float x, float y, float z) { m[0] = x; m[1] = y; m[2] = z; }
	float &operator[](int i) { return m[i]; }
	const float &operator[](int i) const { return m[i]; }
};
inline cS3DVector3_007B5430 operator+(const cS3DVector3_007B5430 &a, const cS3DVector3_007B5430 &b) { return cS3DVector3_007B5430(a[0] + b[0], a[1] + b[1], a[2] + b[2]); }

struct cS3DVector2_007B5430
{
	float m[2];
	cS3DVector2_007B5430(float x, float y) { m[0] = x; m[1] = y; }
	cS3DVector2_007B5430(const cS3DVector2_007B5430 &other) { m[0] = other.m[0]; m[1] = other.m[1]; }
	cS3DVector2_007B5430 operator+(const cS3DVector2_007B5430 &other) const { return cS3DVector2_007B5430(m[0] + other.m[0], m[1] + other.m[1]); }
	cS3DVector2_007B5430 operator*(float scale) const { return cS3DVector2_007B5430(m[0] * scale, m[1] * scale); }
};
extern const cS3DVector2_007B5430 gScreenAxisX_007B5430;                // 0xB0DBBC, screen offset per metre along x
extern const cS3DVector2_007B5430 gScreenAxisY_007B5430;                // 0xB0DBC4
extern const cS3DVector2_007B5430 gScreenAxisZ_007B5430;                // 0xB0DBCC
struct cS3DMatrix3_007B5430
{
	cS3DVector3_007B5430 rows[3];
	void SetColumn(int i, const cS3DVector3_007B5430 &v) { rows[0][i] = v[0]; rows[1][i] = v[1]; rows[2][i] = v[2]; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3_007B5430(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3_007B5430(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3_007B5430(0.0f, 0.0f, 1.0f));
	}
};
struct cS3DTransform_007B5430
{
	unsigned char changeCount;       // +0x00
	unsigned char changeFlags;       // +0x01, 1: moved, 2: scaled, 4: rotated
	cS3DMatrix3_007B5430 rotation;            // +0x04
	cS3DVector3_007B5430 position;            // +0x28
	float scale;                     // +0x34
	cS3DTransform_007B5430() : changeCount(0), changeFlags(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3_007B5430 &place)
	{
		position = place;
		changeFlags |= 1;
		changeCount++;
	}
};
template <class T> struct cAutoRef_007B5430
{
	T *object;
	cAutoRef_007B5430() : object(0) {}
	cAutoRef_007B5430(const cAutoRef_007B5430 &other) : object(other.object) { if (object) object->AddRef(); }
	~cAutoRef_007B5430() { if (object) object->Release(); }
	T *operator->() const { return object; }
	T **AsPointer() { if (object) { T *old = object; object = 0; old->Release(); } return &object; }
};
struct cISC4VisualEffect_007B5430
{
	virtual void vfn_0x00();
	virtual uint32_t AddRef();                        // +0x04
	virtual uint32_t Release();                       // +0x08
	virtual void Start(int mode);                     // +0x0c
	virtual void Stop(int mode);                      // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void SetEffectTransform(const cS3DTransform_007B5430 &transform);   // +0x1c
};
struct cISC4EffectsManager_007B5430
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect_007B5430 **out);   // +0x1c
};
struct cISC43DRender_007B5430 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); };
struct cISC4RegionalCity_007B5430
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc(); virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c(); virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
	virtual void GetPointsOfInterest(uint32_t type, std::vector<cS3DVector3_007B5430> &out);   // +0x120
};
struct cISC4Region_007B5430 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual cISC4RegionalCity_007B5430 **GetCity(int x, int z); };          // +0x2c
struct cISC4Nation_007B5430 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual cISC4Region_007B5430 *GetRegion(int id); };              // +0x2c
struct cISC4App_007B5430 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual cISC4Nation_007B5430 *GetNation(); };                             // +0x88
extern cISC4App_007B5430 *gApp_007B5430;                                // 0xB43C94
extern cISC4EffectsManager_007B5430 *gEffectsManager_007B5430;              // 0xB43D1C
extern cISC43DRender_007B5430 *g3DRender_007B5430;                // 0xB43DD0

struct tRegionIconType_007B5430 { uint32_t imageID; uint32_t pointOfInterest; const char *effectName; };
extern const tRegionIconType_007B5430 kRegionIconTypes_007B5430[2];     // 0xAB9594, 0: "region_airport", 1: "region_seaport"; 0x007B61B1 loads the images

struct cISC4IconImage_007B5430;
struct tScreenIcon_007B5430
{
	int x, y;
	cISC4IconImage_007B5430 *image;
	tScreenIcon_007B5430(int screenX, int screenY, cISC4IconImage_007B5430 *icon) : x(screenX), y(screenY), image(icon) {}
};
struct sRegionCityInfo_007B5430
{
	char pad_0x00[8];
	int cellX, cellZ;                                 // +0x08
	char pad_0x10[0x34 - 0x10];
	bool rendered;                                    // +0x34
	char pad_0x35[0x70 - 0x35];
	std::list<cAutoRef_007B5430<cISC4VisualEffect_007B5430> > effects;   // +0x70
	std::vector<tScreenIcon_007B5430> icons;                   // +0x74
};
struct tRegionTile_007B5430 { int field_0x00; bool dirty; };
struct tRegionTileMap_007B5430 { char pad_0x00[0xc]; std::vector<tRegionTile_007B5430> tiles; };             // +0x0c

inline int RoundToInt(float value)
{
	float biased = value + 12582912.0f;
	return *(int *)&biased - 0x4b400000;
}

class cSC4WinRegionView
{
public:
	void UpdateCity(sRegionCityInfo_007B5430 *city);

	char pad_0x000[0xdc];
	int regionID;                                     // +0xdc
	char pad_0x0e0[0x100 - 0xe0];
	std::vector<sRegionCityInfo_007B5430 *> cities;            // +0x100
	tRegionTileMap_007B5430 *tileMap;                          // +0x10c
	char pad_0x110[0x11c - 0x110];
	std::vector<cISC4IconImage_007B5430 *> iconImages;         // +0x11c
};
#pragma code_seg(".text$007B5430")
void cSC4WinRegionView::UpdateCity(sRegionCityInfo_007B5430 *city)
{
	city->rendered = false;
	city->icons.clear();
	for (std::list<cAutoRef_007B5430<cISC4VisualEffect_007B5430> >::iterator it = city->effects.begin(), end = city->effects.end(); it != end; ++it)
		(*it)->Stop(0);
	city->effects.clear();
	for (std::vector<tRegionTile_007B5430>::iterator it = tileMap->tiles.begin(), end = tileMap->tiles.end(); it != end; ++it)
		it->dirty = true;
	for (std::vector<sRegionCityInfo_007B5430 *>::iterator it = cities.begin(), end = cities.end(); it != end; ++it)
		(*it)->rendered = false;
	g3DRender_007B5430->vfn_0x50();
	cISC4EffectsManager_007B5430 *effectsManager = gEffectsManager_007B5430;
	cISC4RegionalCity_007B5430 **slot = gApp_007B5430->GetNation()->GetRegion(regionID)->GetCity(city->cellX, city->cellZ);
	if (!slot)
		return;
	cISC4RegionalCity_007B5430 *regionalCity = *slot;
	cS3DVector3_007B5430 origin((float)(city->cellX << 10), 0.0f, (float)(city->cellZ << 10));
	cS3DVector2_007B5430 screenOrigin = gScreenAxisX_007B5430 * origin[0] + gScreenAxisZ_007B5430 * origin[2];
	for (int i = 0; i < 2; i++)
	{
		if (iconImages[i])
		{
			std::vector<cS3DVector3_007B5430> positions;
			regionalCity->GetPointsOfInterest(kRegionIconTypes_007B5430[i].pointOfInterest, positions);
			for (std::vector<cS3DVector3_007B5430>::iterator it = positions.begin(), end = positions.end(); it != end; ++it)
			{
				cS3DVector2_007B5430 screen = gScreenAxisX_007B5430 * (*it)[0] + gScreenAxisY_007B5430 * (*it)[1] + gScreenAxisZ_007B5430 * (*it)[2] + screenOrigin;
				city->icons.push_back(tScreenIcon_007B5430(RoundToInt(screen.m[0]), RoundToInt(screen.m[1]), iconImages[i]));
				cAutoRef_007B5430<cISC4VisualEffect_007B5430> effect;
				if (effectsManager->CreateVisualEffect(kRegionIconTypes_007B5430[i].effectName, effect.AsPointer()))
				{
					cS3DTransform_007B5430 transform;
					cS3DVector3_007B5430 position((*it)[0], (*it)[1], (*it)[2]);
					transform.SetPosition(position + origin);
					effect->SetEffectTransform(transform);
					effect->Start(0);
					city->effects.push_back(effect);
				}
			}
		}
	}
}
#pragma code_seg()
