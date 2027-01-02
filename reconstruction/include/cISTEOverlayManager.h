#ifndef SC4_CISTEOVERLAYMANAGER_H
#define SC4_CISTEOVERLAYMANAGER_H
// cISTEOverlayManager (IID 0x895D6544): puts textures on the terrain or the water: decals, rings of decals, height maps and shadows. 28 slots,
// pure in the class table 0x00AB3930; cSTEOverlayManager fills them in 0x00AB39E8. The Mac build names the functions of that class, the types of
// their parameters and the two nested types. The places of the four AddDecal functions and of
// AddHeightMap in it are not proven; they come from what the functions do. An address is the function of cSTEOverlayManager in the slot. Names of parameters are ours.
// An id is the number of an overlay; with bit 31 set it is the number of a decal, and 0xffffffff is none. The Add functions return the new id.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"
#include "cS3DVector2.h"

struct cGZPersistResourceKey;
class cS3DBoundingBox;
struct cS3DTransform;
struct cS3DVector3;
class cRZString;
class cISC4CachedStringTexture;
class cS3DTextureBinding;

class cISTEOverlayManager : public cIGZUnknown
{
public:
	// How an overlay is mixed with what lies below it. No names of its values are known.
	enum tDrawMode {};

	// Where a decal lies. Names of the fields are ours. 0x0073A1B0 makes the texture transform from them (it adds offsetU to both coordinates
	// and never reads offsetV), and 0x00582090 fills those behind turns.
	struct cDecalInfo
	{
		cDecalInfo() : position(0.0f, 0.0f) {}   // written out in 0x00582090

		cS3DVector2 position;   // the centre, x and z of the world
		float size;             // +0x08
		float turns;            // +0x0c, rotation, 1 is a full turn
		float aspectRatio;      // +0x10, times the one of the texture: depth = size * aspectRatio * height / width of the texture
		float repeatU;          // +0x14
		float repeatV;          // +0x18
		float offsetU;          // +0x1c
		float offsetV;          // +0x20
	};

	virtual uint32_t AddDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns) = 0;   // slot 6, 0x007361B0
	virtual uint32_t AddDecal(const cGZPersistResourceKey &textureKey, const cS3DVector2 &position, float size, float turns) = 0;   // slot 5, 0x00736150
	virtual uint32_t AddDecal(const cS3DTextureBinding *texture, const cS3DVector2 &position, float size, float turns) = 0;   // slot 4, 0x0073BF10
	virtual uint32_t AddDecal(const cISC4CachedStringTexture *texture, const cS3DVector2 &position, float size, float turns) = 0;   // slot 3, 0x0073C0B0
	virtual uint32_t AddRingDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns) = 0;   // slot 7, 0x0073B170
	virtual uint32_t AddHeightMap(uint32_t textureInstance) = 0;   // 0x0073C9A0
	virtual uint32_t AddShadowDecal(uint32_t textureInstance, const cS3DVector2 &position, float size, float turns, bool flipped) = 0;   // slot 10, 0x00735480
	virtual uint32_t AddShadowDecal(const cGZPersistResourceKey &textureKey, const cS3DVector2 &position, float size, float turns, bool flipped) = 0;   // slot 9, 0x0073B3B0
	virtual uint32_t AddShadow(const cS3DTextureBinding *texture, int32_t vertexCount, const cS3DVector3 *positions, const cS3DVector2 *textureCoordinates, const cS3DBoundingBox &bounds, const cS3DTransform &transform) = 0;   // slot 11, 0x0073C0D0
	virtual void MoveDecal(uint32_t id, const cS3DVector2 &position) = 0;   // 0x0073AD80
	virtual void UpdateDecalInfo(uint32_t id, const cDecalInfo &info) = 0;   // 0x0073ADE0
	virtual void DecalInfo(uint32_t id, cDecalInfo *info) const = 0;   // 0x00736490
	virtual void RemoveOverlay(uint32_t id) = 0;   // slot 15, 0x007388C0
	virtual void SetOverlayEnabled(uint32_t id, bool enabled) = 0;   // 0x00737E50
	virtual void SetOverlayAlpha(uint32_t id, float alpha) = 0;   // 0x00737F00
	virtual void SetOverlayColor(uint32_t id, const cS3DVector3 &color) = 0;   // 0x00738010
	virtual void SetOverlayDrawMode(uint32_t id, tDrawMode mode) = 0;   // 0x007380C0
	virtual void SetOverlayFlags(uint32_t id, uint32_t flags) = 0;   // slot 20, 0x007364F0
	virtual void SetHeightMapParams(uint32_t id, float scale, float offset) = 0;   // 0x00738160, scale is the height that the texture covers
	virtual bool OverlayIsEnabled(uint32_t id) const = 0;   // 0x00736580
	virtual float OverlayAlpha(uint32_t id) const = 0;   // 0x007365E0
	virtual cS3DVector3 OverlayColor(uint32_t id) const = 0;   // 0x00736640
	virtual tDrawMode OverlayDrawMode(uint32_t id) const = 0;   // slot 25, 0x007366C0
	virtual uint32_t OverlayFlags(uint32_t id) const = 0;   // 0x00736720
	virtual void GetStatsString(cRZString &text) = 0;   // 0x007352A0
};

#endif
