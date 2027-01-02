#include "SC4MessageIDs.h"
#include "SC4ViewUtilities.h"
#include "cIGZMessage2Standard.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec_004B0C10;
extern SC4ViewUtilities *DAT_00b43dd8_004B0C10;
extern float DAT_00a8fe8c_004B0C10[];        // kScrollGranularitySquared in the Mac build, squared distance that triggers a refresh, per zoom level
extern float DAT_00b217f0_004B0C10;
float LengthOfLineSquared_004B0C10(const cS3DVector3 *a, const cS3DVector3 *b);   // 0x5D6F90

#pragma code_seg(".text$004B0C10")
bool cSC4TrafficNetworkMap::DoMessage(cIGZMessage2 *pMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(pMessage);
	uint32_t type = message->GetType();
	switch (type)
	{
	case 0x69247dc7:
		occupancyChanged = true;
		break;

	case kSC4MessagePostCityInit:
		HandlePostCityInit();
		break;

	case kSC4MessageAnimationTick:
	{
		uint32_t time = message->GetData2();
		uint32_t elapsed = message->GetData3();
		DoAnimationTick(time, reinterpret_cast<float &>(elapsed));
		break;
	}

	case kSC4MessageNetworkOccupantUsableChange:
	{
		cISC4NetworkOccupant *occupant = reinterpret_cast<cISC4NetworkOccupant *>(message->GetIGZUnknown());
		bool usable = message->GetData1() != 0;
		if (occupant && usable)
		{
			if (networkFilter->IsOccupantIncluded(occupant->AsOccupant()))
				HandleNetworkOccupantUsable(occupant, true);
		}
		break;
	}

	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = (cISC4Occupant *)message->GetVoid1();
		if (networkFilter->IsOccupantIncluded(occupant))
		{
			cISC4NetworkOccupant *network = 0;
			if (occupant->QueryInterface(0xa821ef94, (void **)&network))
			{
				if (type == kSC4MessageInsertOccupant)
				{
					cIGZUnknown *tunnel = 0;
					if (network->IsOfType(7))
						HandleNetworkOccupantUsable(network, true);
					else if (network->QueryInterface(0x8a4bd52b, (void **)&tunnel))
					{
						tunnel->Release();
						HandleNetworkOccupantUsable(network, true);
					}
					else
						HandleInsertNetworkOccupant(network);
				}
				else if (type == kSC4MessageRemoveOccupant)
					HandleRemoveNetworkOccupant(network);
				network->Release();
			}
		}
		else if (type == kSC4MessageInsertOccupant)
		{
			if (stoplightFilter->IsOccupantIncluded(occupant))
			{
				cS3DVector3 position(DAT_00b217f0_004B0C10, DAT_00b217f0_004B0C10, DAT_00b217f0_004B0C10);
				occupant->GetPosition(&position);
				int cellX, cellZ;
				DAT_00b43cec_004B0C10->PositionToCell(position.x, position.z, cellX, cellZ);
				cISC4NetworkOccupant *network = FindNetworkOccupant(cellX, cellZ);
				if (network)
				{
					IntersectionMap::iterator it = intersections.find(network);
					if (it != intersections.end())
						UpdateIntersectionProps(network, (*it).second, true);
				}
			}
		}
		else if (type == kSC4MessageRemoveOccupant)
		{
			if (occupant->GetType() == 0xc7cc75f1 && occupant->IsOccupantGroup(0x4005))
			{
				IntersectionMap::iterator it;
				for (it = intersections.begin(); it != intersections.end(); ++it)
				{
					IntersectionArray &intersection = (*it).second;
					std::list<cSC4TrafficAutomaton *>::iterator train = intersection.trains.begin();
					std::list<cSC4TrafficAutomaton *>::iterator last = intersection.trains.end();
					while (train != last)
					{
						cISC4Automaton *automaton = *train;
						if (automaton->AsOccupant() == occupant)
						{
							automaton->Release();
							train = intersection.trains.erase(train);
							if (intersection.trains.empty())
								intersection.needsPropUpdate = true;
						}
						else
							++train;
					}
				}
			}
		}
		break;
	}

	case kSC4MessageViewTChange3:
		if (!isScrolling)
		{
			SC4ViewUtilities *viewUtilities = DAT_00b43dd8_004B0C10;
			if (LengthOfLineSquared_004B0C10(&viewPosition, &viewUtilities->position) > DAT_00a8fe8c_004B0C10[viewUtilities->zoom])
			{
				viewPosition = viewUtilities->position;
				HandleViewChanged();
			}
		}
		break;

	case kSC4MessageViewZRChange3:
		HandleViewChanged();
		break;

	case kSC4MessageMouseScrollBegin:
		isScrolling = true;
		break;

	case kSC4MessageMouseScrollEnd:
		isScrolling = false;
		HandleViewChanged();
		break;
	}
	return true;
}
#pragma code_seg()
