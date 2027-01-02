#include <algorithm>
#include <list>
#include "cIGZCommandParameterSet.h"
#include "cIGZMessage2Standard.h"
#include "cIGZVariant.h"
#include "cISC4Lot.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "SC4Rect.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "SC4MessageIDs.h"

bool IsDeveloped_0069CCE0_0069CCE0(uint8_t state);   // 0x00695260, true for the lot states 2 and 3

#pragma code_seg(".text$0069CCE0")
bool cSC4BuildingDevelopmentSimulator::DoMessage(cIGZMessage2 *genericMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(genericMessage);
	switch (message->GetType())
	{
	case 0x230e27ac:   // a cheat code was typed
		switch (message->GetData1())
		{
		case 0x6ab6a2d7:
			cheatCoffeeBar = !cheatCoffeeBar;
			break;
		case 0x491865e1:
			cheatIgnorePlumbing = true;
			break;
		case 0x8dad89a:
			cheatIgnorePower = true;
			break;
		}
		break;
	case 0xb99ae81:   // the command PlaceBuilding, 0x0069D240
	{
		cIGZCommandParameterSet *parameters = static_cast<cIGZCommandParameterSet *>(message->GetVoid1());
		uint32_t buildingType = parameters->operator[](0)->GetValUint32();
		float position[3];
		position[0] = parameters->operator[](1)->GetValFloat32();
		position[1] = parameters->operator[](2)->GetValFloat32();
		position[2] = -1.0f;
		AddNewBuildingOccupant(buildingType, position, 2);
		break;
	}
	case kSC4MessageTerrainHeightsChanged:
	{
		uint32_t cornerX = message->GetData1();
		uint32_t cornerZ = message->GetData2();
		uint32_t reason = message->GetData4();
		SC4Rect<int32_t> cells;
		cells.left = (cornerX >> 16) - 1;
		cells.top = (cornerZ >> 16) - 1;
		cells.right = static_cast<uint16_t>(cornerX);
		cells.bottom = static_cast<uint16_t>(cornerZ);
		if (cells.left < 0)
			cells.left = 0;
		if (cells.right >= cellCountX)
			cells.right = cellCountX - 1;
		if (cells.top < 0)
			cells.top = 0;
		if (cells.bottom >= cellCountZ)
			cells.bottom = cellCountZ - 1;
		DoTerrainChanged(cells, reason);
		break;
	}
	case kSC4MessageSimNewDay:
	{
		int32_t day = message->GetData3();
		DoIdle(5);
		DoDailySimulation(day);
		break;
	}
	case 0x66956810:
	case kSC4MessageSimNewMonth:
		DoMonthlySimulation();
		break;
	case kSC4MessageSimIdle:
		DoIdle(message->GetData3());
		break;
	case kSC4MessageInsertOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db) && (occupant->IsOccupantGroup(0x150a) || occupant->IsOccupantGroup(0x150b)))
		{
			specialBuildings.push_back(occupant);
			occupant->AddRef();
		}
		break;
	}
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db) && (occupant->IsOccupantGroup(0x150a) || occupant->IsOccupantGroup(0x150b)))
		{
			tOccupantList::iterator it = std::find(specialBuildings.begin(), specialBuildings.end(), occupant);
			if (it != specialBuildings.end())
			{
				cISC4Occupant *found = *it;
				specialBuildings.erase(it);
				found->Release();
			}
		}
		break;
	}
	case 0xe8bda2e7:
	{
		cISC4Lot *lot = static_cast<cISC4Lot *>(message->GetIGZUnknown());
		if (lot && lot->GetBuildingType(false))
		{
			uint32_t oldState = message->GetData1();
			bool developed = IsDeveloped_0069CCE0_0069CCE0(message->GetData2());
			if (developed != IsDeveloped_0069CCE0_0069CCE0(oldState))
			{
				int32_t wealth = message->GetData4();
				DoBuildingChanged(lot, wealth, developed);
			}
		}
		break;
	}
	}
	return true;
}
#pragma code_seg()
