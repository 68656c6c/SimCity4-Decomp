#include "cIGZMessageServer2.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4FloraSimulator.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISC4PlumbingSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4PropManager.h"
#include "cISC4Simulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISTETerrain.h"
#include "cRZString.h"
#include "cSC4LotDeveloper.h"
#include "SC4MessageIDs.h"

class cISC4AnimationTimer_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual bool AddTickNotification(cIGZMessageTarget2 *target, uint32_t interval);   // +0x14
};
namespace SL { cISC4AnimationTimer_006CB9A0 *ATM(); }   // 0x00602600

class cSC4BlockingLotOccupantFilter : public cIGZUnknown
{
public:
	static void *operator new(size_t size);   // 0x005E55E0
	cSC4BlockingLotOccupantFilter();          // 0x006C3C00
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[8];
};

// walks the cells of an area row by row; class as in the matched 0x0072E080
class ScanningIterator
{
public:
	static void *operator new(size_t size);   // 0x005E55E0
	ScanningIterator();                       // 0x0060CE90
	void SetArea(const SC4Rect<int32_t> &newArea);     // 0x0060C890
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	SC4Rect<int32_t> area;               // +0x10
};

// codegen-only: visible body of 0x0060C890 (integrated), as in the matched 0x0072E080: the binary stores the two zeros of the
// area before the last city call; with only the declaration they are stored after it
inline __declspec(noinline) void ScanningIterator::SetArea(const SC4Rect<int32_t> &newArea)
{
	area = newArea;
	if (area.right < area.left)
		area.right = area.left;
	if (area.bottom < area.top)
		area.bottom = area.top;
}

extern cISC4City *DAT_00b43cec_006CB9A0;
extern cISC4LotManager *DAT_00b43d08_006CB9A0;
extern cISC4OccupantManager *DAT_00b43d0c_006CB9A0;
extern cISC4PropManager *DAT_00b43d10_006CB9A0;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_006CB9A0;
extern cISC4PowerSimulator *DAT_00b43da0_006CB9A0;
extern cISC4PlumbingSimulator *DAT_00b43d94_006CB9A0;
extern cISC4FloraSimulator *DAT_00b43d80_006CB9A0;
extern cISTETerrain *DAT_00b43cf4_006CB9A0;
extern cISC4TrafficSimulator *DAT_00b43da8_006CB9A0;
extern cISC4Demolition *DAT_00b43d00_006CB9A0;
extern cISC4Simulator *DAT_00b43d5c_006CB9A0;
extern cIGZMessageServer2 *DAT_00b43ccc_006CB9A0;
extern bool DAT_00b49ae8_006CB9A0;

// Gets the simulators and managers the developer works with, creates the lot filter and the scanning iterator over the city's
// 4 x 4 cell blocks, and registers for the clock and occupant messages.

#pragma code_seg(".text$006CB9A0")
bool cSC4LotDeveloper::Init()
{
	if (!mInitialized)
	{
		if (!DAT_00b49ae8_006CB9A0)
			DAT_00b49ae8_006CB9A0 = true;
		ReadSimulatorTunableValues();
		if (!mCity)
		{
			mCity = DAT_00b43cec_006CB9A0;
			if (!mCity)
				return false;
			mCity->AddRef();
		}
		mCellCountX = mCity->CellCountX();
		mCellCountZ = mCity->CellCountZ();
		if (!mLotManager)
		{
			mLotManager = DAT_00b43d08_006CB9A0;
			if (!mLotManager)
				return false;
			mLotManager->AddRef();
		}
		if (!mOccupantManager)
		{
			mOccupantManager = DAT_00b43d0c_006CB9A0;
			if (!mOccupantManager)
				return false;
			mOccupantManager->AddRef();
		}
		if (!mPropManager)
		{
			mPropManager = DAT_00b43d10_006CB9A0;
			if (!mPropManager)
				return false;
			mPropManager->AddRef();
		}
		if (!mBuildingDevelopmentSimulator)
		{
			mBuildingDevelopmentSimulator = DAT_00b43d68_006CB9A0;
			if (!mBuildingDevelopmentSimulator)
				return false;
			mBuildingDevelopmentSimulator->AddRef();
		}
		if (!mPowerSimulator)
		{
			mPowerSimulator = DAT_00b43da0_006CB9A0;
			if (!mPowerSimulator)
				return false;
			mPowerSimulator->AddRef();
		}
		if (!mPlumbingSimulator)
		{
			mPlumbingSimulator = DAT_00b43d94_006CB9A0;
			if (!mPlumbingSimulator)
				return false;
			mPlumbingSimulator->AddRef();
		}
		if (!mFloraSimulator)
		{
			mFloraSimulator = DAT_00b43d80_006CB9A0;
			if (!mFloraSimulator)
				return false;
			mFloraSimulator->AddRef();
		}
		if (!mTerrain)
		{
			mTerrain = DAT_00b43cf4_006CB9A0;
			if (!mTerrain)
				return false;
			mTerrain->AddRef();
			mVertexCountX = mTerrain->CellCountX() + 1;
			mCitySizeX = static_cast<int32_t>(mTerrain->CellCountX()) * mTerrain->CellWidth();
			mCitySizeZ = static_cast<int32_t>(mTerrain->CellCountZ()) * mTerrain->CellWidth();
		}
		if (!mTrafficSimulator)
		{
			mTrafficSimulator = DAT_00b43da8_006CB9A0;
			if (!mTrafficSimulator)
				return false;
			mTrafficSimulator->AddRef();
		}
		if (!mDemolition)
		{
			mDemolition = DAT_00b43d00_006CB9A0;
			mDemolition->AddRef();
		}
		if (!mLotFilter)
		{
			mLotFilter = new cSC4BlockingLotOccupantFilter;
			mLotFilter->AddRef();
		}
		mDailyPass.state = 0;
		if (!mDailyPass.blockIterator)
			mDailyPass.blockIterator = new ScanningIterator;
		mDailyPass.blockIterator->SetArea(SC4Rect<int32_t>(0, 0, mCity->CellCountX() / 4 - 1, mCity->CellCountZ() / 4 - 1));

		cISC4Simulator *clock = DAT_00b43d5c_006CB9A0;
		if (!clock)
			return false;
		cRZString name("cSC4LotDeveloper");
		clock->AddAgent(this, 0, name, 2);
		clock->AddAgent(this, 4, name, 2);
		clock->AddAgent(this, 6, name, 2);
		if (!mMessageServer)
		{
			mMessageServer = DAT_00b43ccc_006CB9A0;
			if (!mMessageServer)
				return false;
			mMessageServer->AddRef();
			mMessageServer->AddNotification(this, 0x44778234);
			mMessageServer->AddNotification(this, kSC4MessageInsertOccupant);
			mMessageServer->AddNotification(this, kSC4MessageRemoveOccupant);
			mMessageServer->AddNotification(this, 0xe8bda2e7);
			mMessageServer->AddNotification(this, 0xe99b3d4d);
			mMessageServer->AddNotification(this, kSC4MessageTerrainHeightsChanged);
			mMessageServer->AddNotification(this, 0x8a07ae00);
			mMessageServer->AddNotification(this, kSC4MessageCityEstablished);
			mMessageServer->AddNotification(this, 0x69247dc7);
		}
		SL::ATM()->AddTickNotification(this, 0xc0);
		InitBoundaryRules();
		mForceEmptyLotBaseTextures = !mForceEmptyLotBaseTextures;
		SetForceEmptyLotBaseTextures(!mForceEmptyLotBaseTextures);
		mHasDemand = false;
		field_0x60 = 0;
		mInitialized = true;
	}
	return true;
}
#pragma code_seg()
