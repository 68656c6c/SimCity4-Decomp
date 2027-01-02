#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4LotConfigurationManager.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4PlumbingSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4Simulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4ZoneManager.h"
#include "cSC4TractDeveloper.h"

extern cISC4City *gCity;                                       // 0x00B43CEC
// The first two pointers of sPool, read directly as before: with the whole vector the offsets in the object file are different.
extern cSC4TractDeveloper::CandidateLot **DAT_00b4afcc;        // begin
extern cSC4TractDeveloper::CandidateLot **DAT_00b4afd0;        // end

#define SC4_RELEASE(member) if (member) { member->Release(); member = 0; }
typedef std::map<std::pair<int32_t, int32_t>, cISC4LotConfigurationFilter *> tLotConfigurationFilterMap;
typedef std::vector<cSC4TractDeveloper::CandidateLot *> tCandidateLotVector;

#pragma code_seg(".text$0070B210")
bool cSC4TractDeveloper::Shutdown()
{
	if (mbInitialized)
	{
		mbInitialized = false;
		SC4_RELEASE(mMessageServer)
		gCity->GetSimulator()->RemoveAgent(static_cast<cIGZMessageTarget2 *>(this));
		SC4_RELEASE(mCity)
		SC4_RELEASE(mBuildingDevelopmentSimulator)
		SC4_RELEASE(mLandValueSimulator)
		SC4_RELEASE(mLotDeveloper)
		if (mLotConfigurationManager)
		{
			tLotConfigurationFilterMap::iterator end = mLotConfigurationFilters.end();
			for (tLotConfigurationFilterMap::iterator it = mLotConfigurationFilters.begin(); it != end; ++it)
			{
				cISC4LotConfigurationFilter *filter = it->second;
				mLotConfigurationManager->UnregisterLotConfigurationFilter(filter);
				operator delete(filter);
			}
			mLotConfigurationFilters.clear();
			mLotConfigurationManager->Release();
			mLotConfigurationManager = 0;
		}
		SC4_RELEASE(mLotManager)
		SC4_RELEASE(mPlumbingSimulator)
		SC4_RELEASE(mPowerSimulator)
		SC4_RELEASE(mTrafficSimulator)
		SC4_RELEASE(mZoneManager)
		FreeGrowthDatabase();
		for (tCandidateLotVector::iterator it = mState.candidateLots.begin(); it != mState.candidateLots.end(); ++it)
			delete *it;
		mState.candidateLots.clear();
		for (cSC4TractDeveloper::CandidateLot **it = DAT_00b4afcc; it != DAT_00b4afd0; ++it)
			delete *it;
		DAT_00b4afd0 = DAT_00b4afcc;
	}
	return true;
}
#pragma code_seg()
