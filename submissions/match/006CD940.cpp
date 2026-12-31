// cSC4LotDeveloper::DoMessage. Every case leaves the switch with break, but for the new day and one early return false.
// Inferred: the case for 0x66956816 and its empty handler (they leave no code; taken over from the earlier draft).
#include <deque>
#include <algorithm>
#include "cISC424HourClock.h"
#include "cISC4Demand.h"
#include "cISC4DemandSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4Simulator.h"
#include "cIGZMessage2Standard.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cRZMessage2Standard.h"
#include "cRZRect.h"

extern cISC424HourClock *DAT_00b43dbc_006CD940;
extern cISC4Simulator *DAT_00b43d5c_006CD940;
extern cISC4DemandSimulator *DAT_00b43d74_006CD940;
extern const float DAT_00a81054;   // 0.0f

class cSC4LotDeveloper : public cISC4LotDeveloper, public cIGZMessageTarget2
{
public:
	virtual bool DoMessage(cIGZMessage2 *message);

	void SwitchNightChangeBuildings(int mode);   // 0x006CBE50
	bool DoDailySimulation();                    // 0x006CD770
	void OnSimulatorEvent() {}   // inferred: the compare tree has one more case, which leaves no code
	void UpdateRegion(const cRZRect &region);    // 0x006CBF40
	void DoOccupantInserted(void *occupant);     // 0x006C8F80
	void DoOccupantRemoved(void *occupant);      // 0x006C8830
	void DoAnimationTick(uint32_t seconds);      // 0x006CBD60
	void CreateLotProps(cISC4Lot *lot, cISC4LotConfiguration *configuration, bool flag);   // 0x006C7860
	void AddLotFlora(cISC4Lot *lot, cISC4LotConfiguration *configuration, bool flag);      // 0x006CD2B0
	void FUN_006c9c80(cISC4Lot *lot, cISC4LotConfiguration *configuration, bool flag);     // handles the configuration's objects of type 7

	char pad_0x08[0x14 - 0x08];
	cIGZMessageServer2 *mMessageServer;       // +0x14
	char pad_0x18[0x24 - 0x18];
	cISC4LotManager *mLotManager;             // +0x24
	char pad_0x28[0x5d - 0x28];
	bool mFlag_0x5d;   // 0x5d and 0x5e are requests for the next pass of DoDailySimulation
	bool mFlag_0x5e;
	bool mHasDemand;
	int mField_0x60;   // a simulator date number, compared by DoDailySimulation
	std::deque<cISC4BuildingOccupant *> mOccupants;
	std::deque<cISC4BuildingOccupant *>::iterator mNext;
	int mNightMode;
};

#pragma code_seg(".text$006CD940")
bool cSC4LotDeveloper::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *msg = static_cast<cIGZMessage2Standard *>(message);
	switch (msg->GetType())
	{
	case 0x8a07ae00:   // the power of the cells of a rectangle has changed
	{
		cRZRect cells(reinterpret_cast<int>(msg->GetData1()), reinterpret_cast<int>(msg->GetData2()),
			reinterpret_cast<int>(msg->GetData3()), reinterpret_cast<int>(msg->GetData4()));
		UpdateRegion(cells);
		break;
	}
	case 0x44778234:   // day or night
		switch (reinterpret_cast<int>(msg->GetData2()))
		{
		case 1:
			if (DAT_00b43dbc_006CD940->GetVisualTimeMode() == 1)
			{
				SwitchNightChangeBuildings(1);
				cRZMessage2Standard *note = new cRZMessage2Standard();
				note->AddRef();
				note->SetType(0xa6b79621);
				mMessageServer->MessagePost(note, false);
				note->Release();
			}
			else
			{
				mNightMode = 1;
				std::random_shuffle(mOccupants.begin(), mOccupants.end());
				mNext = mOccupants.begin();
			}
			break;
		case 0:
			if (DAT_00b43dbc_006CD940->GetVisualTimeMode() == 2)
			{
				SwitchNightChangeBuildings(2);
				cRZMessage2Standard *note = new cRZMessage2Standard();
				note->AddRef();
				note->SetType(0xa6b79621);
				mMessageServer->MessagePost(note, false);
				note->Release();
			}
			else
			{
				mNightMode = 2;
				std::random_shuffle(mOccupants.begin(), mOccupants.end());
				mNext = mOccupants.begin();
			}
			break;
		}
		break;
	case 0x278e6003:
		msg->GetData1();
		msg->GetData2();
		msg->GetData4();
		break;
	case 0x26d31ec4:
		mField_0x60 = DAT_00b43d5c_006CD940->GetSimDateNumber() + 31;
		break;
	case 0x66956814:   // new day
		return DoDailySimulation();
	// The developer is an agent of the simulator for events 0, 4 and 6 (Init, 0x006CB9A0): 0x66956810, new day (0x66956814)
	// and new month (0x66956816). Only the new day leaves code; the case for 0x66956816 and the empty handler are inferred
	// from the compare tree, as in the earlier draft.
	case 0x66956810:
	case 0x66956816:
		OnSimulatorEvent();
		break;
	case 0x69247dc7:
		mHasDemand = DAT_00b43d74_006CD940->GetDemand(0x2000, 0x20000)->QueryDemandValue() > DAT_00a81054;
		break;
	case 0x99ef1142:
	{
		uint32_t occupantType = reinterpret_cast<uint32_t>(msg->GetData3());
		if (occupantType == 0x278128a0)
			DoOccupantInserted(msg->GetVoid1());
		else if (occupantType == 0xc772bf98)
		{
			mFlag_0x5d = true;
			mFlag_0x5e = true;
		}
		break;
	}
	case 0x86ad10ee:
		if (mNightMode == 0)
			return false;
		DoAnimationTick(reinterpret_cast<uint32_t>(msg->GetData2()) / 1000);
		break;
	case 0x99ef1143:
	{
		uint32_t occupantType = reinterpret_cast<uint32_t>(msg->GetData3());
		if (occupantType != 0x278128a0)
		{
			if (occupantType == 0xc772bf98)
			{
				mFlag_0x5d = true;
				mFlag_0x5e = true;
			}
		}
		else
			DoOccupantRemoved(msg->GetVoid1());
		break;
	}
	case 0xe99b3d4d:
	{
		cISC4Lot *source;
		if (msg->GetIGZUnknown()->QueryInterface(0xe818fced, (void **)&source))
		{
			int32_t x, z;
			source->GetLocation(x, z);
			cISC4Lot *lot = mLotManager->GetLot(x, z, true);
			if (lot)
			{
				int state = lot->GetState();
				if (state == 3 || state == 4)
					SetNormalLotBaseTexture(lot, lot->GetLotConfiguration(), true);
			}
			source->Release();
		}
		break;
	}
	case 0xe8bda2e7:   // the state of a lot has changed
	{
		int what = reinterpret_cast<int>(msg->GetData1());
		int state = reinterpret_cast<int>(msg->GetData2());
		bool updateTexture = state == 3 || state == 4;
		bool addObjects = what == 2 && state == 3;
		if (!updateTexture && !addObjects)
			break;
		cISC4Lot *source = 0;
		if (msg->GetIGZUnknown()->QueryInterface(0xe818fced, (void **)&source))
		{
			int32_t x, z;
			uint8_t sourceWidth, sourceDepth, width, depth;
			source->GetLocation(x, z);
			source->GetSize(sourceWidth, sourceDepth);
			cISC4Lot *lot = mLotManager->GetLot(x, z, true);
			if (lot)
			{
				cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
				if (configuration)
				{
					lot->GetSize(width, depth);
					if (sourceWidth == width && sourceDepth == depth)
					{
						if (updateTexture)
							SetNormalLotBaseTexture(lot, configuration, true);
						if (addObjects)
						{
							CreateLotProps(lot, configuration, true);
							AddLotFlora(lot, configuration, true);
							FUN_006c9c80(lot, configuration, true);
						}
					}
				}
			}
			source->Release();
		}
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
