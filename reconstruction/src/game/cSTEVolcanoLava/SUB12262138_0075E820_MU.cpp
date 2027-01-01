// cSTEVolcanoLava_0075E820::cSTEVolcanoLava_0075E820 (0075E820). Map entry layouts from UpdateSteamEffects (0075EBD0) and TickDecals (0075EA60).
#include <map>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZRandom.h"
#include "SC4Rect.h"
#include "cIGZMessageTarget2.h"
#include "cISC4ViewObject3D.h"
#include "RandomIterator.h"



class cISTETerrain_0075E820;
class cIGZTexture_0075E820;

struct tSurfacePoint_0075E820;

struct tLavaVertex_0075E820
{
	float x, y, z;
	uint8_t color[4];
	float u, v;
};

class cSTEVolcanoLava_0075E820 : public cISC4ViewObject3D, public cRZUnknown, public cIGZMessageTarget2
{
public:
	struct tDecalInfo_0075E820
	{
		cIGZUnknown *mDecal;
		uint32_t mTime;
	};
	struct tSteamInfo_0075E820
	{
		int mVertex;
		cIGZUnknown *mEffect;
	};

	cSTEVolcanoLava_0075E820();
	virtual ~cSTEVolcanoLava_0075E820();

	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Update(SC4DrawContext *context);
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);
	virtual bool DoMessage(cIGZMessage2 *message);

private:
	bool mbInitialized_0075E820;             // +0x10
	bool field_0x11_0075E820;
	bool field_0x12_0075E820;
	cISTETerrain_0075E820 *mTerrain_0075E820;         // +0x14
	cIGZUnknown *field_0x18_0075E820;
	float field_0x1c;
	int mCellCountX, mCellCountZ;   // +0x20
	int field_0x28, field_0x2c, field_0x30, field_0x34, field_0x38, field_0x3c, field_0x40;
	tSurfacePoint_0075E820 *mSurfacePoints_0075E820;  // +0x44
	uint8_t *field_0x48_0075E820;
	uint8_t pad_0x4c[0x40];
	int field_0x8c_0075E820;
	float field_0x90, field_0x94;
	cRZRandom mRandom;              // +0x98
	tLavaVertex_0075E820 mSideVertices[4];   // +0xb0
	float field_0x110_0075E820, field_0x114_0075E820;
	std::map<int, tSteamInfo_0075E820> mSteamEffects;   // +0x118
	std::map<int, tDecalInfo_0075E820> mDecals;         // +0x124
	int field_0x130, field_0x134_0075E820, field_0x138_0075E820;
	cIGZUnknown *field_0x13c_0075E820;
	RandomIterator mBurnCells; // +0x140
	int mBurnRadius_0075E820;                // +0x170
	int field_0x174_0075E820;
};

#pragma code_seg(".text$0075E820")
cSTEVolcanoLava_0075E820::cSTEVolcanoLava_0075E820()
	: mbInitialized_0075E820(false), field_0x11_0075E820(false), field_0x12_0075E820(false), mTerrain_0075E820(0), field_0x18_0075E820(0),
	  mSurfacePoints_0075E820(0), field_0x48_0075E820(0), field_0x8c_0075E820(0), field_0x110_0075E820(5e-6f), field_0x114_0075E820(0.0f),
	  field_0x134_0075E820(0), field_0x138_0075E820(0), field_0x13c_0075E820(0), mBurnRadius_0075E820(7), field_0x174_0075E820(100)
{
}
#pragma code_seg()
