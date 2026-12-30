// cSC4NetworkTool::Init: loads the settings of the network type and prepares the tool, on first use only.
// Class layout as in the integrated 0x0062F760 and 0x006278A0.
#include <math.h>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#pragma intrinsic(tan)

struct tBridgeType_006269C0                               // 0x178 bytes
{
	char pad_0x00[0x98];
	bool field_0x98;
	char pad_0x99[0x178 - 0x99];
};
struct tPlacementParams_006269C0                          // copied by 0x00626860
{
	tPlacementParams_006269C0 &operator=(const tPlacementParams_006269C0 &other);   // 0x00626860

	float maxSlope;
	char pad_0x04[0x18 - 4];
	float maxSlopeAngle;                         // +0x18
	char pad_0x1c[0xac - 0x1c];
};
struct sNetworkTypeInfo_006269C0                          // 0x114 bytes
{
	char pad_0x00[0x30];
	std::vector<tBridgeType_006269C0> bridgeTypes;        // +0x30
	char pad_0x3c[0x50 - 0x3c];
	tPlacementParams_006269C0 placement;                  // +0x50
	char pad_0xfc[0x114 - 0xfc];
};
extern sNetworkTypeInfo_006269C0 gNetworkTypes_006269C0[13];       // 0x00B452C8
extern bool gRulesLoaded_006269C0;                        // 0x00B452A8
extern const uint32_t gNetworkToolIDs_006269C0[13];       // 0x00AA8428
extern const uint32_t gNetworkFlags_006269C0[13];         // 0x00AA835C

bool ForgetRules_006269C0();                              // 0x006232F0
void ReloadRules_006269C0();                              // 0x006253D0
void CollectFlags_006269C0(std::vector<tBridgeType_006269C0> *types, std::vector<uint32_t> *flagged0x99, std::vector<uint32_t> *flagged0x98);   // 0x0062F9D0

class cSC4NetworkPreview : public cIGZUnknown
{
public:
	cSC4NetworkPreview();                        // 0x00620AD0
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool Init();                                 // 0x0061FD10

private:
	char pad_0x04[0x58 - 4];
};
class cSC4NetworkORFilter : public cIGZUnknown
{
public:
	cSC4NetworkORFilter();                       // 0x0061F510
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	char pad_0x04[8];
	uint32_t networkFlags;                       // +0x0c
};

class cISC4Occupant : public cIGZUnknown
{
public:
	virtual bool Init();                         // +0x0c
	virtual bool Shutdown();                     // +0x10
};
class cISC4NetworkOccupant
{
public:
	virtual void vfn_0x00();
};
class cSC4NetworkOccupant : public cISC4NetworkOccupant, public cISC4Occupant
{
public:
	cSC4NetworkOccupant(int constructVirtualBases);   // 0x0061BDD0; the argument is the compiler's own
	static void *operator new(size_t size);           // 0x00619E90
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

private:
	char pad_0x08[0x180 - 8];
};

class cIGZApp
{
public:
#define SLOT(n) virtual void vfn_##n();
#define SLOTS4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
#define SLOTS32(a, b, c, d) SLOTS4(a) SLOTS4(b) SLOTS4(c) SLOTS4(d)
	SLOTS32(0x0, 0x1, 0x2, 0x3) SLOTS32(0x4, 0x5, 0x6, 0x7) SLOTS32(0x8, 0x9, 0xa, 0xb) SLOTS32(0xc, 0xd, 0xe, 0xf)
	SLOTS4(0x10) SLOT(0x110)
	virtual void vfn_0x114(bool (*callback)(), int);
};
struct tRendererState_006269C0
{
	char pad_0x00[0x14];
	uint32_t field_0x14;
};
class cISC4Renderer
{
public:
	SLOTS4(0x0) SLOTS4(0x1) SLOT(0x20) SLOT(0x24)
	virtual tRendererState_006269C0 *vfn_0x28();
	SLOT(0x2c) SLOTS4(0x3) SLOTS4(0x4) SLOTS4(0x5) SLOTS4(0x6) SLOTS4(0x7)
	virtual void vfn_0x80(cSC4NetworkPreview *preview, int, int);
};
class cISC4City
{
public:
	SLOTS32(0x0, 0x1, 0x2, 0x3) SLOTS32(0x4, 0x5, 0x6, 0x7) SLOT(0x80)
	virtual cIGZUnknown *vfn_0x84();
	SLOT(0x88) SLOT(0x8c) SLOTS4(0x9) SLOTS4(0xa) SLOTS4(0xb) SLOTS32(0xc, 0xd, 0xe, 0xf)
	SLOTS32(0x10, 0x11, 0x12, 0x13) SLOTS4(0x14) SLOTS4(0x15) SLOTS4(0x16) SLOT(0x170)
	virtual int CellCountX();                    // +0x174
	virtual int CellCountZ();                    // +0x178
};
class cISTETerrain : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT(0x10) SLOT(0x14)
	virtual float CellSize();                    // +0x18
};
class cIGZMessageTarget2 : public cIGZUnknown
{
};
class cIGZMessageServer2 : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT(0x10)
	virtual void AddNotification(cIGZMessageTarget2 *target, uint32_t type);   // +0x14
};
extern cIGZApp *gApp_006269C0;                            // 0x00B43C94
extern cISC4Renderer *gRenderer_006269C0;                 // 0x00B43DD0
extern cISC4City *gCity_006269C0;                         // 0x00B43CEC
extern cISTETerrain *gTerrain_006269C0;                   // 0x00B43CF4
extern cIGZUnknown *gOccupantManager_006269C0;            // 0x00B43D0C
extern cIGZMessageServer2 *gMessageServer_006269C0;       // 0x00B43CCC

class cISC4NetworkTool
{
public:
	SLOTS32(0x0, 0x1, 0x2, 0x3) SLOTS32(0x4, 0x5, 0x6, 0x7) SLOTS32(0x8, 0x9, 0xa, 0xb) SLOTS32(0xc, 0xd, 0xe, 0xf)
	SLOTS4(0x10) SLOTS4(0x11) SLOTS4(0x12) SLOT(0x130) SLOT(0x134) SLOT(0x138)
	virtual void vfn_0x13c(uint32_t id);
};
class cSC4NetworkTool : public cISC4NetworkTool, public cIGZMessageTarget2
{
public:
	bool Init();                                 // slot 3 of the vtable at 0x00AA8748

private:
	char pad_0x008[0x18 - 8];
	bool mInitialized;                           // +0x018
	char pad_0x019[0x44 - 0x19];
	cISTETerrain *mTerrain;                      // +0x044
	cIGZUnknown *mOccupantManager;               // +0x048
	cIGZUnknown *field_0x04c;
	char pad_0x050[0xfc - 0x50];
	uint32_t field_0x0fc;
	char pad_0x100[0x1f0 - 0x100];
	cRZAutoRefCount<cSC4NetworkPreview> mPreview;   // +0x1f0
	char pad_0x1f4[0x238 - 0x1f4];
	float mCellSize;                             // +0x238
	float mMaxStepHeight;                        // +0x23c, over one cell
	int mCellCountX, mCellCountZ;                // +0x240
	int mCornerCountX, mCornerCountZ;            // +0x248
	int mCornerOffsets[16];                      // +0x250, index steps in a grid of corner heights
	tPlacementParams_006269C0 mPlacement;                 // +0x290
	std::vector<uint32_t> mBridgePieces;         // +0x33c
	std::vector<uint32_t> mOtherPieces;          // +0x348
	bool mHasBridges;                            // +0x354
	sNetworkTypeInfo_006269C0 *mTypeInfo;                 // +0x358
	int mNetworkType;                            // +0x35c
	uint32_t mFilterNetworks;                  // +0x360
	cSC4NetworkORFilter *mFilter;                // +0x364
};

#pragma code_seg(".text$006269C0")
bool cSC4NetworkTool::Init()
{
	if (!mInitialized)
	{
		mTypeInfo = &gNetworkTypes_006269C0[mNetworkType];
		if (!gRulesLoaded_006269C0)
		{
			gRulesLoaded_006269C0 = true;
			gApp_006269C0->vfn_0x114(ForgetRules_006269C0, 0);
			ReloadRules_006269C0();
		}
		vfn_0x13c(gNetworkToolIDs_006269C0[mNetworkType]);

		mPreview = new cSC4NetworkPreview;
		mPreview->Init();
		gRenderer_006269C0->vfn_0x80(mPreview, 5, 1000);

		// a network outside the shared set is only filtered with its own kind
		const uint32_t sharedNetworks = 0x1f4f;
		int type = mNetworkType;
		mFilterNetworks = sharedNetworks;
		uint32_t ownFlag = gNetworkFlags_006269C0[type];
		if (!(ownFlag & sharedNetworks))
			mFilterNetworks = ownFlag;
		mFilter = new cSC4NetworkORFilter;
		mFilter->AddRef();
		mFilter->networkFlags = mFilterNetworks;

		mPlacement = mTypeInfo->placement;
		CollectFlags_006269C0(&mTypeInfo->bridgeTypes, &mBridgePieces, &mOtherPieces);
		sNetworkTypeInfo_006269C0 *typeInfo = mTypeInfo;
		mHasBridges = false;
		for (uint32_t i = 0; i < mTypeInfo->bridgeTypes.size(); i++)
		{
			if (&typeInfo->bridgeTypes[i].field_0x98)   // the original tests the address, not the value
				mHasBridges = true;
		}

		cISC4City *city = gCity_006269C0;
		mCellCountX = city->CellCountX();
		mCornerCountX = mCellCountX + 1;
		mCellCountZ = city->CellCountZ();
		mCornerCountZ = mCellCountZ + 1;
		int row = mCornerCountX;
		mCornerOffsets[0] = row + 1;
		mCornerOffsets[1] = row;
		mCornerOffsets[2] = row;
		mCornerOffsets[3] = 0;
		mCornerOffsets[4] = 0;
		mCornerOffsets[5] = 1;
		mCornerOffsets[6] = 1;
		mCornerOffsets[7] = row + 1;
		mCornerOffsets[8] = 1;
		mCornerOffsets[9] = 1;
		mCornerOffsets[10] = row + 1;
		mCornerOffsets[11] = row + 1;
		mCornerOffsets[12] = row;
		mCornerOffsets[13] = row;
		mCornerOffsets[14] = 0;
		mCornerOffsets[15] = 0;

		mTerrain = gTerrain_006269C0;
		if (mTerrain)
		{
			mTerrain->AddRef();
			mCellSize = mTerrain->CellSize();
		}
		mOccupantManager = gOccupantManager_006269C0;
		if (mOccupantManager)
			mOccupantManager->AddRef();
		field_0x04c = city->vfn_0x84();
		if (field_0x04c)
			field_0x04c->AddRef();
		mMaxStepHeight = tan(mPlacement.maxSlopeAngle) * mCellSize;

		tRendererState_006269C0 *state;
		if (gRenderer_006269C0 && (state = gRenderer_006269C0->vfn_0x28()) != 0)
			field_0x0fc = state->field_0x14;
		else
			field_0x0fc = 0;

		// one occupant is set up and thrown away again
		cRZAutoRefCount<cISC4Occupant> occupant(new cSC4NetworkOccupant(1));
		occupant->Init();
		occupant->Shutdown();
		occupant = 0;

		if (gMessageServer_006269C0)
			gMessageServer_006269C0->AddNotification(this, 0xa6b79602);
		mInitialized = true;
	}
	return true;
}
#pragma code_seg()
