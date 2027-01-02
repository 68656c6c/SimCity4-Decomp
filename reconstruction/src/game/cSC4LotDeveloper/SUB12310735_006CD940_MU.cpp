#include <deque>
#include <algorithm>
#include "cISC424HourClock.h"
#include "cISC4Demand.h"
#include "cISC4DemandSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Simulator.h"
#include "cIGZMessage2Standard.h"
#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4LotDeveloper.h"
#include "SC4MessageIDs.h"

extern cISC424HourClock *DAT_00b43dbc_006CD940;
extern cISC4Simulator *DAT_00b43d5c_006CD940;
extern cISC4DemandSimulator *DAT_00b43d74_006CD940;
extern const float DAT_00a81054;   // 0.0f

inline void OnSimulatorEvent_006CD940() {}   // inferred: the compare tree has one more case, which leaves no code

// Every case leaves the switch with break, but for the new day and one early return false.

#pragma code_seg(".text$006CD940")
bool cSC4LotDeveloper::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *msg = static_cast<cIGZMessage2Standard *>(message);
	switch (msg->GetType())
	{
	case 0x8a07ae00:   // the power of the cells of a rectangle has changed
	{
		SC4Rect<int32_t> cells(msg->GetData1(), msg->GetData2(),
			msg->GetData3(), msg->GetData4());
		DoPowerChanged(cells);
		break;
	}
	case 0x44778234:   // day or night
		switch (msg->GetData2())
		{
		case 1:
			if (DAT_00b43dbc_006CD940->GetVisualTimeMode() == 1)
			{
				SwitchNightChangeBuildings(1);
				cRZMessage2Standard *note = new cRZMessage2Standard();
				note->AddRef();
				note->SetType(kSC4MessagePostViewRefresh);
				mMessageServer->MessagePost(note, false);
				note->Release();
			}
			else
			{
				mNightMode = 1;
				std::random_shuffle(mNightChangeBuildings.begin(), mNightChangeBuildings.end());
				mNextNightChange = mNightChangeBuildings.begin();
			}
			break;
		case 0:
			if (DAT_00b43dbc_006CD940->GetVisualTimeMode() == 2)
			{
				SwitchNightChangeBuildings(2);
				cRZMessage2Standard *note = new cRZMessage2Standard();
				note->AddRef();
				note->SetType(kSC4MessagePostViewRefresh);
				mMessageServer->MessagePost(note, false);
				note->Release();
			}
			else
			{
				mNightMode = 2;
				std::random_shuffle(mNightChangeBuildings.begin(), mNightChangeBuildings.end());
				mNextNightChange = mNightChangeBuildings.begin();
			}
			break;
		}
		break;
	case kSC4MessageTerrainHeightsChanged:
		msg->GetData1();
		msg->GetData2();
		msg->GetData4();
		break;
	case kSC4MessageCityEstablished:
		field_0x60 = DAT_00b43d5c_006CD940->GetSimDateNumber() + 31;
		break;
	case kSC4MessageSimNewDay:   // new day
		return DoDailySimulation();
	// The developer is an agent of the simulator for events 0, 4 and 6 (Init, 0x006CB9A0): 0x66956810, new day (0x66956814)
	// and new month (0x66956816). Only the new day leaves code; the case for 0x66956816 and the empty handler are inferred
	// from the compare tree, as in the earlier draft.
	case 0x66956810:
	case kSC4MessageSimNewMonth:
		OnSimulatorEvent_006CD940();
		break;
	case 0x69247dc7:
		mHasDemand = DAT_00b43d74_006CD940->GetDemand(0x2000, 0x20000)->QueryDemandValue() > DAT_00a81054;
		break;
	case kSC4MessageInsertOccupant:
	{
		uint32_t occupantType = msg->GetData3();
		if (occupantType == 0x278128a0)
			DoOccupantInserted(static_cast<cISC4Occupant *>(msg->GetVoid1()));
		else if (occupantType == 0xc772bf98)
		{
			mFlag_0x5D = true;
			mFlag_0x5E = true;
		}
		break;
	}
	case kSC4MessageAnimationTick:
		if (mNightMode == 0)
			return false;
		DoAnimationTick(msg->GetData2() / 1000);
		break;
	case kSC4MessageRemoveOccupant:
	{
		uint32_t occupantType = msg->GetData3();
		if (occupantType != 0x278128a0)
		{
			if (occupantType == 0xc772bf98)
			{
				mFlag_0x5D = true;
				mFlag_0x5E = true;
			}
		}
		else
			DoOccupantRemoved(static_cast<cISC4Occupant *>(msg->GetVoid1()));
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
		int what = msg->GetData1();
		int state = msg->GetData2();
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
							AddLotProps(lot, configuration, true);
							AddLotFlora(lot, configuration, true);
							AddNetworkConnectionNodes(lot, configuration, true);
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
