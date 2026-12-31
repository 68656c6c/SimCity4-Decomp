// cSTEOverlayManager::AddShadowDecal: adds a decal with a shadow texture and returns its index with bit 31 set, or -1.
#include <vector>
#include <math.h>
#include "gzcom.h"
#include "cRZRect.h"

extern float DAT_00b4b3c8;                           // nS3D::k_zero, start value of the vectors

// The assignment is the one of the integrated copy assignment of the record, 0x00735820
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other) { if (&other != this) *this = other.p; return *this; }
	cRZAutoRefCount &operator=(T *q)
	{
		if (q != p)
		{
			T *old = p;
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

class cOverlayTexture
{
public:
	void AddRef();                                   // 0x004664A0
	void Release();                                  // 0x008090E0
};
struct tSize
{
	uint32_t width, height;
};
class cIOverlayResource : public cIGZUnknown {};
struct tTextureInfo
{
	char pad_0x00[0xc];
	tSize size;                                      // +0x0c
	char pad_0x14[0x8];
};
class cITextureManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual bool GetTexture(uint32_t id, cOverlayTexture **texture) = 0;             // +0x14
	virtual bool GetMaskTexture(uint32_t id, cOverlayTexture **texture) = 0;         // +0x18
	virtual void vfn_0x1c() = 0;
	virtual void GetTextureInfo(cOverlayTexture *texture, tTextureInfo &info) = 0;   // +0x20
};
struct cS3DRect
{
	float left, top, right, bottom;
};
class cITerrainView : public cIGZUnknown {};           // the slots of its own are not used here

struct cS3DVector4
{
	float x, y, z, w;
	cS3DVector4() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8), w(DAT_00b4b3c8) {}
	cS3DVector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
	cS3DVector4(const cS3DVector4 &o) { x = o[0]; y = o[1]; z = o[2]; w = o[3]; }
	cS3DVector4 &operator=(const cS3DVector4 &o) { x = o[0]; y = o[1]; z = o[2]; w = o[3]; return *this; }
	cS3DVector4 &operator+=(const cS3DVector4 &o) { x += o[0]; y += o[1]; z += o[2]; w += o[3]; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
	cS3DVector4 operator-() const { return cS3DVector4(-x, -y, -z, -w); }
	cS3DVector4 operator*(float s) const { return cS3DVector4(x * s, y * s, z * s, w * s); }
};
struct cS3DMatrix4
{
	cS3DVector4 rows[4];
	cS3DMatrix4() {}
	// codegen-only: __forceinline on this constructor, the assignment and the product (the plain forms are called, not expanded)
	__forceinline cS3DMatrix4(const cS3DVector4 &row0, const cS3DVector4 &row1, const cS3DVector4 &row2, const cS3DVector4 &row3)
	{
		SetRow(0, row0);
		SetRow(1, row1);
		SetRow(2, row2);
		SetRow(3, row3);
	}
	__forceinline cS3DMatrix4 &operator=(const cS3DMatrix4 &o)
	{
		SetRow(0, o.rows[0]);
		SetRow(1, o.rows[1]);
		SetRow(2, o.rows[2]);
		SetRow(3, o.rows[3]);
		return *this;
	}
	void SetRow(int i, const cS3DVector4 &row) { rows[i] = row; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector4(1.0f, 0.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector4(0.0f, 1.0f, 0.0f, 0.0f));
		SetColumn(2, cS3DVector4(0.0f, 0.0f, 1.0f, 0.0f));
		SetColumn(3, cS3DVector4(0.0f, 0.0f, 0.0f, 1.0f));
	}
	cS3DVector4 GetColumn(int i) const { return cS3DVector4(rows[0][i], rows[1][i], rows[2][i], rows[3][i]); }
	void SetColumn(int i, const cS3DVector4 &v) { rows[0][i] = v[0]; rows[1][i] = v[1]; rows[2][i] = v[2]; rows[3][i] = v[3]; }
};
// codegen-only: the parentheses around the sums (without them the order of the additions differs)
__forceinline cS3DMatrix4 operator*(const cS3DMatrix4 &a, const cS3DMatrix4 &b)
{
	return cS3DMatrix4(
		cS3DVector4(
			(b.rows[0][0] * a.rows[0][0] + b.rows[1][0] * a.rows[0][1] + b.rows[2][0] * a.rows[0][2] + b.rows[3][0] * a.rows[0][3]),
			(b.rows[0][1] * a.rows[0][0] + b.rows[1][1] * a.rows[0][1] + b.rows[2][1] * a.rows[0][2] + b.rows[3][1] * a.rows[0][3]),
			(b.rows[0][2] * a.rows[0][0] + b.rows[1][2] * a.rows[0][1] + b.rows[2][2] * a.rows[0][2] + b.rows[3][2] * a.rows[0][3]),
			(b.rows[0][3] * a.rows[0][0] + b.rows[1][3] * a.rows[0][1] + b.rows[2][3] * a.rows[0][2] + b.rows[3][3] * a.rows[0][3])),
		cS3DVector4(
			(b.rows[0][0] * a.rows[1][0] + b.rows[1][0] * a.rows[1][1] + b.rows[2][0] * a.rows[1][2] + b.rows[3][0] * a.rows[1][3]),
			(b.rows[0][1] * a.rows[1][0] + b.rows[1][1] * a.rows[1][1] + b.rows[2][1] * a.rows[1][2] + b.rows[3][1] * a.rows[1][3]),
			(b.rows[0][2] * a.rows[1][0] + b.rows[1][2] * a.rows[1][1] + b.rows[2][2] * a.rows[1][2] + b.rows[3][2] * a.rows[1][3]),
			(b.rows[0][3] * a.rows[1][0] + b.rows[1][3] * a.rows[1][1] + b.rows[2][3] * a.rows[1][2] + b.rows[3][3] * a.rows[1][3])),
		cS3DVector4(
			(b.rows[0][0] * a.rows[2][0] + b.rows[1][0] * a.rows[2][1] + b.rows[2][0] * a.rows[2][2] + b.rows[3][0] * a.rows[2][3]),
			(b.rows[0][1] * a.rows[2][0] + b.rows[1][1] * a.rows[2][1] + b.rows[2][1] * a.rows[2][2] + b.rows[3][1] * a.rows[2][3]),
			(b.rows[0][2] * a.rows[2][0] + b.rows[1][2] * a.rows[2][1] + b.rows[2][2] * a.rows[2][2] + b.rows[3][2] * a.rows[2][3]),
			(b.rows[0][3] * a.rows[2][0] + b.rows[1][3] * a.rows[2][1] + b.rows[2][3] * a.rows[2][2] + b.rows[3][3] * a.rows[2][3])),
		cS3DVector4(
			(b.rows[0][0] * a.rows[3][0] + b.rows[1][0] * a.rows[3][1] + b.rows[2][0] * a.rows[3][2] + b.rows[3][0] * a.rows[3][3]),
			(b.rows[0][1] * a.rows[3][0] + b.rows[1][1] * a.rows[3][1] + b.rows[2][1] * a.rows[3][2] + b.rows[3][1] * a.rows[3][3]),
			(b.rows[0][2] * a.rows[3][0] + b.rows[1][2] * a.rows[3][1] + b.rows[2][2] * a.rows[3][2] + b.rows[3][2] * a.rows[3][3]),
			(b.rows[0][3] * a.rows[3][0] + b.rows[1][3] * a.rows[3][1] + b.rows[2][3] * a.rows[3][2] + b.rows[3][3] * a.rows[3][3])));
}

// codegen-only: the flags are changed through a reference
inline void SetBits(uint32_t &value, uint32_t bits, int on)
{
	if (on)
		value |= bits;
	else
		value &= ~bits;
}

struct tOverlay                                      // 0xB4 bytes
{
	tOverlay();                                      // 0x00735F40
	tOverlay(const tOverlay &other);                 // 0x007359F0

	enum { kScaled = 2 };
	void SetFlag(uint32_t flag, int on) { SetBits(flags, flag, on); }

	int next;
	uint32_t flags;                                  // +0x04
	uint8_t drawMode;                                // +0x08
	short field_0x0a;
	cRZRect cells;                                   // +0x0c
	cS3DMatrix4 textureTransform;                     // +0x1c
	cS3DMatrix4 inverseTransform;                     // +0x5c, textureTransform * (scale .5, translation .25)
	float alpha;                                     // +0x9c
	float color[3];                                  // +0xa0
	cRZAutoRefCount<cOverlayTexture> texture;        // +0xac
	cRZAutoRefCount<cIOverlayResource> resource;     // +0xb0
};
struct tVec2
{
	float x, y;
	tVec2() {}
	tVec2(float ax, float ay) : x(ax), y(ay) {}
	tVec2(const tVec2 &o) { x = o[0]; y = o[1]; }
	tVec2 &operator=(const tVec2 &o) { x = o[0]; y = o[1]; return *this; }
	float operator[](int i) const { return (&x)[i]; }
	tVec2 &operator*=(float factor) { x *= factor; y *= factor; return *this; }
};
// The binary compares the bits of the two scales with those of 1.0f.
inline bool IsOne(const float &value)
{
	return reinterpret_cast<const int &>(value) == 0x3f800000;
}
struct tDecal                                        // 0x30 bytes
{
	tDecal() : heightScale(1.0f), uScale(1.0f), vScale(1.0f), offset(0.0f), field_0x24(0.0f) {}
	int HasScale() const { return !(IsOne(uScale) && IsOne(vScale)); }

	int next;
	tVec2 position;                                  // +0x04
	float size;                                      // +0x0c
	float rotation;                                  // +0x10, in turns
	float heightScale;                               // +0x14
	float uScale, vScale;                            // +0x18
	float offset;                                    // +0x20, added to u and v
	float field_0x24;
	float aspectRatio;                               // +0x28
	int overlay;                                     // +0x2c
};
struct tRingDecal                                    // 0x24 bytes
{
	int next;
	int overlays[8];
};

// A pool of slots with a list of the free ones; both ends of that list are -1 when no slot is free.
template <class T> struct tSlotPool
{
	std::vector<T> slots;
	int firstFree;
	int lastFree;

	int Add(const T &value);                         // 0x0073AEC0, 0x00739EC0, 0x00739FC0
};

template <class T> int tSlotPool<T>::Add(const T &value)
{
	if (firstFree == -1)
	{
		slots.push_back(value);
		slots.back().next = -1;
		return slots.size() - 1;
	}
	int index = firstFree;
	if (index == lastFree)
	{
		firstFree = -1;
		lastFree = -1;
	}
	else
		firstFree = slots[index].next;
	slots[index] = value;
	slots[index].next = -1;
	return index;
}

class cSTEOverlayManager
{
public:
	virtual void vfn_0x00() = 0;
	void UpdateDecal(const tDecal &decal, bool updateNow);
	int AddShadowDecal(uint32_t textureId, const tVec2 &position, float size, float rotation, bool flip);
	void UpdateOverlayCells(int index, const cRZRect &cells);                   // 0x007393B0
	void UpdateRingDecal(tRingDecal &ring, const cS3DRect &area, bool updateNow);   // 0x007394B0
	void AddOverlay(int index);                      // 0x00738A10
	char pad_0x04[0x15 - 4];
	bool field_0x15;
	uint8_t layer;                                   // +0x16
	char pad_0x17;
	int field_0x18;                                  // +0x18
	char pad_0x1c[0x68 - 0x1c];
	float cellsPerMetre;                             // +0x68
	char pad_0x6c[0x78 - 0x6c];
	cRZRect bounds;                                  // +0x78
	cRZAutoRefCount<cITerrainView> view;             // +0x88
	cRZAutoRefCount<cIGZUnknown> field_0x8c;
	cRZAutoRefCount<cITextureManager> textures;      // +0x90
	int field_0x94;
	tSlotPool<tOverlay> overlays;                    // +0x98
	tSlotPool<tDecal> decals;                        // +0xac
	tSlotPool<tRingDecal> ringDecals;                // +0xc0
};
void __cdecl GetCoveredCells(const cS3DRect &area, cRZRect &cells);   // 0x00735380

// 0x0073A1B0, not matched yet. codegen-only: this body and that of tSlotPool::Add have to be visible to the caller below. cl then
// knows that neither function keeps the address of the decal.
// Builds the texture transform of a decal from its position, size, aspect ratio and rotation, gives it to the overlay
// of the decal (or to the eight overlays of a ring decal) and updates the cells the overlay covers.
inline void cSTEOverlayManager::UpdateDecal(const tDecal &decal, bool updateNow)
{
	float aspect = decal.aspectRatio * decal.heightScale;
	cS3DMatrix4 transform;
	transform.SetIdentity();
	float scale = 1.0f / decal.size;
	tVec2 half(decal.size, aspect * decal.size);
	half *= 0.5f;
	cS3DVector4 columnU(1.0f, 0.0f, 0.0f, half.x - decal.position.x);
	transform.SetColumn(0, columnU * scale * decal.uScale);
	cS3DVector4 columnV(0.0f, 0.0f, 1.0f, half.y - decal.position.y);
	float inverseAspect = 1.0f / aspect;
	transform.SetColumn(1, columnV * (inverseAspect * scale) * decal.vScale);
	transform.rows[3].x += decal.offset;
	transform.rows[3].y += decal.offset;

	if (decal.rotation != 0.0f)
	{
		float angle = decal.rotation * 6.2831855f;
		float cosine = (float)cos(angle);
		float sine = (float)sin(angle);
		tVec2 center = decal.position;
		cS3DMatrix4 rotation;
		rotation.SetIdentity();
		rotation.rows[0].x = cosine;
		rotation.rows[0].z = sine;
		rotation.rows[2].x = -sine;
		rotation.rows[2].z = cosine;
		// keeps the centre of the decal in place
		rotation.rows[3].x = center.y * sine + center.x * (1.0 - cosine);
		rotation.rows[3].z = center.y * (1.0 - cosine) - center.x * sine;
		transform = rotation * transform;
		if (!decal.HasScale())
		{
			float absCosine = fabs(cosine);
			float absSine = fabs(sine);
			half.x *= absSine * aspect + absCosine;
			half.y *= absSine * inverseAspect + absCosine;
		}
	}

	cS3DRect area;
	area.left = (decal.position.x - half.x) * cellsPerMetre;
	area.top = (decal.position.y - half.y) * cellsPerMetre;
	area.right = (half.x + decal.position.x) * cellsPerMetre;
	area.bottom = (half.y + decal.position.y) * cellsPerMetre;
	if (decal.overlay & 0x80000000)
	{
		tRingDecal &ring = ringDecals.slots[decal.overlay & 0x7fffffff];
		for (int i = 0; i < 8; i++)
		{
			tOverlay &overlay = overlays.slots[ring.overlays[i]];
			overlay.textureTransform = transform;
			overlay.SetFlag(tOverlay::kScaled, decal.HasScale());
		}
		UpdateRingDecal(ring, area, updateNow);
	}
	else
	{
		tOverlay &overlay = overlays.slots[decal.overlay];
		overlay.textureTransform = transform;
		overlay.SetFlag(tOverlay::kScaled, decal.HasScale());
		cRZRect cells;
		GetCoveredCells(area, cells);
		if (updateNow)
			UpdateOverlayCells(decal.overlay, cells);
		else
			overlay.cells.Intersect(bounds, cells);
	}
}
#pragma code_seg(".text$0073B3B0")
int cSTEOverlayManager::AddShadowDecal(uint32_t textureId, const tVec2 &position, float size, float rotation, bool flip)
{
	if (field_0x18 == 0)
		return -1;
	tDecal decal;
	decal.position = position;
	decal.size = size;
	decal.rotation = rotation;
	cRZAutoRefCount<cOverlayTexture> texture;
	textures->GetMaskTexture(textureId, &texture.p);
	if (!texture)
		return -1;
	tTextureInfo info;
	textures->GetTextureInfo(texture, info);
	// codegen-only: the ratio in a local of its own (without it the order of one sum differs)
	float aspectRatio = (float)info.size.height / (float)info.size.width;
	decal.aspectRatio = aspectRatio;
	tOverlay overlay;
	overlay.texture = texture.p;                 // the assignment from a pointer, not the copy assignment
	overlay.SetFlag(8, true);                    // set on every shadow decal
	decal.overlay = overlays.Add(overlay);
	UpdateDecal(decal, false);
	int index = decal.overlay;
	tOverlay &added = overlays.slots[index];
	if (flip)                                    // mirrors v: v = 1 - v (column 3 is 0, 0, 0, 1)
	{
		cS3DVector4 column = added.textureTransform.GetColumn(1);
		column = -column;
		column += added.textureTransform.GetColumn(3);
		added.textureTransform.SetColumn(1, column);
	}
	// the mask uses the middle half of the texture: scale .5, translation .25
	const cS3DMatrix4 scale(cS3DVector4(0.5f, 0.0f, 0.0f, 0.0f),
		cS3DVector4(0.0f, 0.5f, 0.0f, 0.0f),
		cS3DVector4(0.0f, 0.0f, 1.0f, 0.0f),
		cS3DVector4(0.25f, 0.25f, 0.0f, 1.0f));
	added.inverseTransform = added.textureTransform * scale;
	AddOverlay(index);
	return decals.Add(decal) | 0x80000000;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
