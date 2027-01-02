#ifndef SC4_CSTEOVERLAYMANAGER_H
#define SC4_CSTEOVERLAYMANAGER_H

// cSTEOverlayManager: keeps and draws the overlays of the terrain or of the water (0xfc bytes). cSTETerrainView3D has four: 0 for the land,
// 1 for the water, 2 and 3 the same for overlays that change often (0x0075C420). Class, nested types and functions are names of the Mac build
// unless marked. Bases and virtual functions: class tables 0x00AB39E8 (cISTEOverlayManager), 0x00AB39D0 (cISC4ViewObject3D), 0x00AB39B8
// (cRZUnknown) and 0x00AB39A8 (cIGZMessageTarget2). Names of the fields are ours. They are shown by the constructor (0x0073BC20), Init()
// (0x0073CB60), Shutdown() (0x0073AC90), the destructor (0x0073BE00) and the functions named beside them.
#include <bitset>
#include <slist>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cISC4ViewObject3D.h"
#include "cISTEOverlayManager.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZUnknown.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"
#include "SC4DrawContext.h"

class cIS3DTextureBindingFactory;
class cISTETerrain;
class cSTETerrainView3D;
class cSTEVertBufExtn;
template <class T> struct SC4Rect;

extern float DAT_00b4b3c8;   // nS3D::k_zero in the source file of this class, 0

// A texture that the driver has loaded. Counted, without virtual functions.
class cS3DTextureBinding
{
public:
	uint32_t AddRef();    // 0x004664A0
	uint32_t Release();   // 0x008090E0

	const uint32_t *textureId;   // what SetTexture() gets in 0x00736790 is read through it; the constructor of the Mac build takes this type
	int32_t field_0x04;
	cIS3DTextureBindingFactory *factory;   // +0x08, Release() gives the binding back to it when one reference is left
	int32_t refCount;                      // +0x0c
};

// A text drawn into a texture. Names of the two functions from the Mac build; 0x0073AF80 and 0x00736790 call them.
class cISC4CachedStringTexture : public cIGZUnknown
{
public:
	struct cSize { uint32_t width, height; };   // our name

	virtual cSize GetTextureSize() const = 0;   // slot 3, 0x005D8130
	virtual uint32_t GetTextureId() = 0;        // slot 4, 0x005D8020
};

// The constructors of the vector and the matrix are expanded in 0x00735F40 and 0x0073A1B0.
struct cS3DVector4
{
	__forceinline cS3DVector4() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8), w(DAT_00b4b3c8) {}
	cS3DVector4(float newX, float newY, float newZ, float newW) : x(newX), y(newY), z(newZ), w(newW) {}
	__forceinline cS3DVector4(const cS3DVector4 &other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

	__forceinline cS3DVector4 &operator=(const cS3DVector4 &other)
	{
		x = other[0];
		y = other[1];
		z = other[2];
		w = other[3];
		return *this;
	}

	float &operator[](int index) { return (&x)[index]; }
	float operator[](int index) const { return (&x)[index]; }

	float x, y, z, w;
};

struct cS3DMatrix4
{
	__forceinline cS3DMatrix4() {}
	__forceinline explicit cS3DMatrix4(bool)   // the identity matrix
	{
		rows[0][0] = 1.0f; rows[1][0] = 0.0f; rows[2][0] = 0.0f; rows[3][0] = 0.0f;
		rows[0][1] = 0.0f; rows[1][1] = 1.0f; rows[2][1] = 0.0f; rows[3][1] = 0.0f;
		rows[0][2] = 0.0f; rows[1][2] = 0.0f; rows[2][2] = 1.0f; rows[3][2] = 0.0f;
		rows[0][3] = 0.0f; rows[1][3] = 0.0f; rows[2][3] = 0.0f; rows[3][3] = 1.0f;
	}
	__forceinline cS3DMatrix4(const cS3DMatrix4 &other)   // 0x007359F0 fills the rows before it copies them
	{
		rows[0] = other.rows[0];
		rows[1] = other.rows[1];
		rows[2] = other.rows[2];
		rows[3] = other.rows[3];
	}
	__forceinline cS3DMatrix4 &operator=(const cS3DMatrix4 &other)
	{
		rows[0] = other.rows[0];
		rows[1] = other.rows[1];
		rows[2] = other.rows[2];
		rows[3] = other.rows[3];
		return *this;
	}

	__forceinline cS3DMatrix4(const cS3DVector4 &row0, const cS3DVector4 &row1, const cS3DVector4 &row2, const cS3DVector4 &row3)
	{
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
		rows[3] = row3;
	}

	cS3DVector4 &operator[](int index) { return rows[index]; }
	const cS3DVector4 &operator[](int index) const { return rows[index]; }

	cS3DVector4 rows[4];
};

// Expanded in 0x00737870. cl adds the terms in the order of the program only with the sums in parentheses.
__forceinline cS3DMatrix4 operator*(const cS3DMatrix4 &a, const cS3DMatrix4 &b)
{
	return cS3DMatrix4(
		cS3DVector4((a[0][0] * b[0][0] + a[0][1] * b[1][0] + a[0][2] * b[2][0] + a[0][3] * b[3][0]),
			(a[0][0] * b[0][1] + a[0][1] * b[1][1] + a[0][2] * b[2][1] + a[0][3] * b[3][1]),
			(a[0][0] * b[0][2] + a[0][1] * b[1][2] + a[0][2] * b[2][2] + a[0][3] * b[3][2]),
			(a[0][0] * b[0][3] + a[0][1] * b[1][3] + a[0][2] * b[2][3] + a[0][3] * b[3][3])),
		cS3DVector4((a[1][0] * b[0][0] + a[1][1] * b[1][0] + a[1][2] * b[2][0] + a[1][3] * b[3][0]),
			(a[1][0] * b[0][1] + a[1][1] * b[1][1] + a[1][2] * b[2][1] + a[1][3] * b[3][1]),
			(a[1][0] * b[0][2] + a[1][1] * b[1][2] + a[1][2] * b[2][2] + a[1][3] * b[3][2]),
			(a[1][0] * b[0][3] + a[1][1] * b[1][3] + a[1][2] * b[2][3] + a[1][3] * b[3][3])),
		cS3DVector4((a[2][0] * b[0][0] + a[2][1] * b[1][0] + a[2][2] * b[2][0] + a[2][3] * b[3][0]),
			(a[2][0] * b[0][1] + a[2][1] * b[1][1] + a[2][2] * b[2][1] + a[2][3] * b[3][1]),
			(a[2][0] * b[0][2] + a[2][1] * b[1][2] + a[2][2] * b[2][2] + a[2][3] * b[3][2]),
			(a[2][0] * b[0][3] + a[2][1] * b[1][3] + a[2][2] * b[2][3] + a[2][3] * b[3][3])),
		cS3DVector4((a[3][0] * b[0][0] + a[3][1] * b[1][0] + a[3][2] * b[2][0] + a[3][3] * b[3][0]),
			(a[3][0] * b[0][1] + a[3][1] * b[1][1] + a[3][2] * b[2][1] + a[3][3] * b[3][1]),
			(a[3][0] * b[0][2] + a[3][1] * b[1][2] + a[3][2] * b[2][2] + a[3][3] * b[3][2]),
			(a[3][0] * b[0][3] + a[3][1] * b[1][3] + a[3][2] * b[2][3] + a[3][3] * b[3][3])));
}

// A list of slots with the number of the slot as its id. Free slots are chained through the field next of T; a used slot has -1 there.
template <class T> class cSC4SlotArray
{
public:
	cSC4SlotArray() : firstFree(-1), lastFree(-1) {}

	uint32_t AddSlot(const T &slot);   // 0x0073AEC0 for cOverlay, 0x00739EC0 for cDecal, 0x00739FC0 for cRingDecal
	void RemoveSlot(uint32_t index);   // 0x00736210 for cDecal, our name
	void Clear()
	{
		slots.clear();
		firstFree = -1;
		lastFree = -1;
	}
	T &operator[](uint32_t index) { return slots[index]; }
	const T &operator[](uint32_t index) const { return slots[index]; }

	std::vector<T> slots;
	int32_t firstFree;    // +0x0c
	int32_t lastFree;     // +0x10
};

// Table 0x00A881D4. It adds the reference count to the interface; the one inline constructor is part of 0x0073BC20.
class cSC4ViewObject3D : public cISC4ViewObject3D, public cRZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005BCB40
	virtual uint32_t AddRef();   // 0x005BE3E0
	virtual uint32_t Release();   // 0x005BCB30
};

class cSTEOverlayManager : public cISTEOverlayManager, public cSC4ViewObject3D, public cIGZMessageTarget2
{
public:
	enum tOverlayFlag   // our names. SetOverlayFlags() can set only kSelfLit, with bit 0 of its argument; 0x0073AF80 also sets 0x80.
	{
		kEnabled = 0x01,       // 0x00737E50
		kRepeated = 0x02,      // 0x0073A1B0
		kShadow = 0x08,        // 0x0073C0D0
		kDecal = 0x10,         // 0x0073B170
		kHeightMap = 0x20,     // 0x00738160
		kSelfLit = 0x40        // 0x007364F0
	};

	// How one texture stage is combined with the others: the ten bytes of cGDCombiner (GLDriver.h) and two more.
	struct cCombiner   // our name
	{
		cCombiner() : colorMode(1), colorArg0(0), colorArg1(3), colorArg2(1), alphaMode(1), alphaArg0(0), alphaArg1(3), alphaArg2(1),
			colorScale(0), alphaScale(0), field_0x0a(0) {}

		uint8_t colorMode, colorArg0, colorArg1, colorArg2;
		uint8_t alphaMode, alphaArg0, alphaArg1, alphaArg2;   // +0x04
		uint8_t colorScale, alphaScale;                       // +0x08
		uint16_t field_0x0a;
	};

	// One texture on a rectangle of cells (0xb4 bytes)
	struct cOverlay
	{
		cOverlay();                                  // 0x00735F40
		cOverlay(const cOverlay &other);             // 0x007359F0
		cOverlay &operator=(const cOverlay &other);  // 0x00735820

		int32_t next;                                // for cSC4SlotArray
		uint32_t flags;                              // +0x04, tOverlayFlag
		uint8_t drawMode;                            // +0x08, tDrawMode
		int16_t field_0x0a;
		cRZRect cells;                               // +0x0c
		cS3DMatrix4 textureTransform;                // +0x1c, from the world to the texture
		cS3DMatrix4 maskTransform;                   // +0x5c, for the mask texture: scale 0.5 and offset 0.25 more, so that the texture fills its middle half (0x0073B3B0)
		float alpha;                                 // +0x9c
		cS3DVector3 color;                           // +0xa0
		cRZAutoRefCount<cS3DTextureBinding> texture; // +0xac
		cRZAutoRefCount<cISC4CachedStringTexture> stringTexture;   // +0xb0
	};

	// A decal: where it lies, and the overlay that shows it (0x30 bytes)
	struct cDecal
	{
		int32_t next;                                // for cSC4SlotArray
		cDecalInfo info;                             // +0x04
		float textureAspectRatio;                    // +0x28
		uint32_t overlay;                            // +0x2c, with bit 31 set the number of a ring decal
	};

	// A decal shown by eight overlays (0x24 bytes)
	struct cRingDecal
	{
		int32_t next;                                // for cSC4SlotArray
		uint32_t overlays[8];                        // +0x04
	};

	cSTEOverlayManager();   // 0x0073BC20
	virtual ~cSTEOverlayManager();   // 0x0073BE00

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00735260
	virtual uint32_t AddRef();   // 0x004302A0
	virtual uint32_t Release();   // 0x004302B0

	// cISTEOverlayManager
	virtual uint32_t AddDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns);   // 0x007361B0
	virtual uint32_t AddDecal(const cGZPersistResourceKey &textureKey, const cS3DVector2 &position, float size, float turns);   // 0x00736150
	virtual uint32_t AddDecal(const cS3DTextureBinding *texture, const cS3DVector2 &position, float size, float turns);   // 0x0073BF10
	virtual uint32_t AddDecal(const cISC4CachedStringTexture *texture, const cS3DVector2 &position, float size, float turns);   // 0x0073C0B0
	virtual uint32_t AddRingDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns);   // 0x0073B170
	virtual uint32_t AddHeightMap(uint32_t textureInstance);   // 0x0073C9A0
	virtual uint32_t AddShadowDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns, bool flipped);   // 0x00735480
	virtual uint32_t AddShadowDecal(const cGZPersistResourceKey &textureKey, const cS3DVector2 &position, float size, float turns, bool flipped);   // 0x0073B3B0
	virtual uint32_t AddShadow(const cS3DTextureBinding *texture, int32_t vertexCount, const cS3DVector3 *positions, const cS3DVector2 *textureCoordinates, const cS3DBoundingBox &bounds, const cS3DTransform &transform);   // 0x0073C0D0
	virtual void MoveDecal(uint32_t id, const cS3DVector2 &position);   // 0x0073AD80
	virtual void UpdateDecalInfo(uint32_t id, const cDecalInfo &info);   // 0x0073ADE0
	virtual void DecalInfo(uint32_t id, cDecalInfo *info) const;   // 0x00736490
	virtual void RemoveOverlay(uint32_t id);   // 0x007388C0
	virtual void SetOverlayEnabled(uint32_t id, bool enabled);   // 0x00737E50
	virtual void SetOverlayAlpha(uint32_t id, float alpha);   // 0x00737F00
	virtual void SetOverlayColor(uint32_t id, const cS3DVector3 &color);   // 0x00738010
	virtual void SetOverlayDrawMode(uint32_t id, tDrawMode mode);   // 0x007380C0
	virtual void SetOverlayFlags(uint32_t id, uint32_t flags);   // 0x007364F0
	virtual void SetHeightMapParams(uint32_t id, float scale, float offset);   // 0x00738160
	virtual bool OverlayIsEnabled(uint32_t id) const;   // 0x00736580
	virtual float OverlayAlpha(uint32_t id) const;   // 0x007365E0
	virtual cS3DVector3 OverlayColor(uint32_t id) const;   // 0x00736640
	virtual tDrawMode OverlayDrawMode(uint32_t id) const;   // 0x007366C0
	virtual uint32_t OverlayFlags(uint32_t id) const;   // 0x00736720
	virtual void GetStatsString(cRZString &text);   // 0x007352A0

	// cISC4ViewObject3D
	virtual bool Update(SC4DrawContext *context);   // 0x00739490
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);   // 0x00735290

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00736100

	void Init(cSTETerrainView3D *newView, bool newIsDynamic, bool newIsOnWater);   // 0x0073CB60
	void InitDrawStates();   // 0x0073BA10
	void InitOverlayCells();   // 0x0073CB10, our name
	void Shutdown();   // 0x0073AC90
	void DrawOverlays(SC4DrawContext *context);   // 0x00738A50
	void DrawDecals(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<uint32_t> &ids);   // 0x00736790
	void DrawShadows(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<uint32_t> &ids);   // 0x00736BF0
	void DrawShadowsRough(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<uint32_t> &ids);   // 0x00737870
	void DrawRect(SC4DrawContext *context, const cRZRect &rect);   // 0x00735720
	void DrawMixedWaterAndLandRect(SC4DrawContext *context, const cRZRect &rect);   // 0x007356D0

	uint32_t AddDecal(const cISC4CachedStringTexture *stringTexture, const cS3DTextureBinding *texture, const cS3DVector2 &position, float size, float turns);   // 0x0073AF80
	uint32_t AddOverlay(const cS3DTextureBinding *texture, const cRZRect &cells, const cS3DMatrix4 &textureTransform, std::bitset<8> flags);   // 0x0073B8A0
	void AddOverlay(uint32_t id);   // 0x00738A10
	void UpdateDecal(const cDecal &decal, bool redisplay);   // 0x0073A1B0
	void UpdateRingDecalOverlays(const cRingDecal &decal, const SC4Rect<float> &rect, bool redisplay);   // 0x007394B0
	void UpdateStaticOverlayRect(uint32_t id, const cRZRect &cells);   // 0x007393B0
	void RedisplayStaticOverlay(uint32_t id);   // 0x00737D40
	void CalcShadowTerrainRect(const cS3DVector3 &direction, int32_t vertexCount, const cS3DVector3 *positions, const cS3DBoundingBox &bounds, cRZRect *cells);   // 0x007354E0
	// The lists of the overlays on each square of cells
	void SDSAdd(uint32_t id, const cRZRect &cells);   // 0x00738230
	void SDSRemove(uint32_t id, const cRZRect &cells);   // 0x007382E0

	bool isInitialized;                                  // +0x14
	bool isDynamic;                                      // +0x15, for overlays that change often: nothing is displayed ahead of drawing
	bool isOnWater;                                      // +0x16
	int32_t shadowDetail;                                // +0x18, a setting. 0: no shadows are added; above 2: DrawOverlays() can take DrawShadows(), else it takes DrawShadowsRough()
	int32_t field_0x1c;                                  // a setting too; DoMessage() reads both again. 4: DrawShadows() uses the mask texture only
	bool field_0x20;                                     // +0x20, true at first, set by DoMessage(); false: DrawOverlays() goes through all overlays of a static manager, not through 0x00738390
	std::vector<cSC4PackedRenderState> drawStates;       // +0x24, five: one for each tDrawMode, and 4 for the shadows
	cSC4PackedRenderState field_0x30;
	cCombiner combiner0, combiner1, combiner2;           // +0x38, set by InitDrawStates() and passed to SetTexCombiner()
	int32_t cellCountX, cellCountZ;                      // +0x5c
	float cellSize;                                      // +0x64
	float cellsPerMeter;                                 // +0x68, 1 / cellSize
	cS3DVector3 terrainSize;                             // +0x6c, in metres; y is the same as x
	cRZRect terrainCells;                                // +0x78
	cRZAutoRefCount<cISTETerrain> terrain;               // +0x88
	cRZAutoRefCount<cSTETerrainView3D> view;             // +0x8c
	cRZAutoRefCount<cIS3DTextureBindingFactory> textures;   // +0x90
	cSTEVertBufExtn *vertexBuffer;                       // +0x94
	cSC4SlotArray<cOverlay> overlays;                    // +0x98
	cSC4SlotArray<cDecal> decals;                        // +0xac
	cSC4SlotArray<cRingDecal> ringDecals;                // +0xc0
	cRZAutoRefCount<cS3DTextureBinding> maskTexture;     // +0xd4, the texture with the instance 0xaa592b77
	int32_t drawnDecalCount, drawnShadowCount;           // +0xd8, GetStatsString()
	uint16_t field_0xe0;
	int32_t squareShift;                                 // +0xe4, a square has 1 << squareShift cells on a side
	int32_t squareCountX, squareCountZ;                  // +0xe8
	std::vector<std::slist<int32_t> > squares;          // +0xf0, the ids of the overlays on each square

private:
	struct CheckLayout;
};

struct cSTEOverlayManager::CheckLayout
{
	typedef char AtIsInitialized[offsetof(cSTEOverlayManager, isInitialized) == 0x14 ? 1 : -1];
	typedef char AtDrawStates[offsetof(cSTEOverlayManager, drawStates) == 0x24 ? 1 : -1];
	typedef char AtCombiner0[offsetof(cSTEOverlayManager, combiner0) == 0x38 ? 1 : -1];
	typedef char AtCellCountX[offsetof(cSTEOverlayManager, cellCountX) == 0x5c ? 1 : -1];
	typedef char AtTerrainCells[offsetof(cSTEOverlayManager, terrainCells) == 0x78 ? 1 : -1];
	typedef char AtOverlays[offsetof(cSTEOverlayManager, overlays) == 0x98 ? 1 : -1];
	typedef char AtDecals[offsetof(cSTEOverlayManager, decals) == 0xac ? 1 : -1];
	typedef char AtRingDecals[offsetof(cSTEOverlayManager, ringDecals) == 0xc0 ? 1 : -1];
	typedef char AtMaskTexture[offsetof(cSTEOverlayManager, maskTexture) == 0xd4 ? 1 : -1];
	typedef char AtSquareShift[offsetof(cSTEOverlayManager, squareShift) == 0xe4 ? 1 : -1];
	typedef char AtSquares[offsetof(cSTEOverlayManager, squares) == 0xf0 ? 1 : -1];
	typedef char Size[sizeof(cSTEOverlayManager) == 0xfc ? 1 : -1];
	typedef char OverlaySize[sizeof(cOverlay) == 0xb4 ? 1 : -1];
	typedef char AtMaskTransform[offsetof(cOverlay, maskTransform) == 0x5c ? 1 : -1];
	typedef char DecalSize[sizeof(cDecal) == 0x30 ? 1 : -1];
	typedef char RingDecalSize[sizeof(cRingDecal) == 0x24 ? 1 : -1];
};

#endif
