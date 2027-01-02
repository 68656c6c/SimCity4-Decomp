#include <list>
#include <stddef.h>
#include <vector>
#include "cIGZMessage2Standard.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NeighborDeal.h"
#include "cISC4Occupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISC4View3DWin.h"
#include "cISC4ViewInputControl.h"
#include "cRZAutoRefCount.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"
#include "gzcom.h"
#include "SC4MessageIDs.h"
#include "SC4Rect.h"

class cISC4DataView_006EFB70 : public cIGZUnknown
{
public:
	virtual void Begin();   // 0x0c
	virtual void End();   // 0x10
	virtual void vfn_0x14_006EFB70();
	virtual void vfn_0x18_006EFB70();
	virtual void vfn_0x1c_006EFB70();
	virtual void vfn_0x20_006EFB70();
	virtual void vfn_0x24_006EFB70();
	virtual void SetArea(SC4Rect<int32_t> area, int value);   // 0x28
};
class cISC4DataViewManager_006EFB70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006EFB70();
	virtual void vfn_0x10_006EFB70();
	virtual cISC4DataView_006EFB70 *GetDataView(int type, int flag);   // 0x14
};
extern cISC4LotManager *gLotManager_00B43D08;
extern cISC4Demolition *gDemolition_00B43D00;
extern cISC4View3DWin *gView3DWin_00B43DC4;
cISC4DataViewManager_006EFB70 *GetDataViewManager_006EFB70();                                        // 0x00602680

#pragma code_seg(".text$006EFB70")
// Reacts to zone and occupant changes, the simulation clock, tool and view requests and neighbor deals.
bool cSC4PowerSimulator::DoMessage(cIGZMessage2 *baseMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(baseMessage);
	switch (message->GetType())
	{
	case kSC4MessageTerrainHeightsChanged:
	{
		int zoneType = message->GetData4();
		if (zoneType == 4 || zoneType == 5)
			break;
		uint32_t cellsX = message->GetData1();
		uint32_t cellsZ = message->GetData2();
		int32_t first[2];
		int32_t last[2];
		first[0] = (cellsX >> 16) - 1;
		first[1] = (cellsZ >> 16) - 1;
		last[0] = (uint16_t)cellsX;
		last[1] = (uint16_t)cellsZ;
		int maxX = city->CellCountX() - 1;
		int maxZ = city->CellCountZ() - 1;
		if (first[0] < 0)
			first[0] = 0;
		if (first[1] < 0)
			first[1] = 0;
		if (last[0] > maxX)
			last[0] = maxX;
		if (last[1] > maxZ)
			last[1] = maxZ;
		DoTerrainHeightsChanged(first, last);
		break;
	}
	case kSC4MessagePostCityInit:
	{
		std::vector<cISC4PowerPoleOccupant *>::iterator it = powerPoles.begin();
		while (it != powerPoles.end())
		{
			cISC4PowerPoleOccupant *pole = *it;
			cRZAutoRefCount<cISC4Occupant> occupant;
			if (pole->QueryInterface(0x26bb767e, occupant.AsPPVoid()) && !occupant->IsFlagSet(1))
			{
				pole->Release();
				it = powerPoles.erase(it);
				powerPoleCount--;
			}
			else
				++it;
		}
		if (RecomputeInfrastructureCosts())
			isUpdateNeeded = true;
		break;
	}
	case kSC4MessageZoningChange:
	{
		const SC4Rect<int32_t> *area = (const SC4Rect<int32_t> *)message->GetVoid2();
		cISC4DataView_006EFB70 *view = GetDataViewManager_006EFB70()->GetDataView(5, 0);
		view->AddRef();
		view->Begin();
		CellChanged(area->left, area->top, area->right, area->bottom);
		view->SetArea(*area, message->GetData3());
		view->End();
		view->Release();
		break;
	}
	case kSC4MessageSimNewDay:
		DoIdle(5);
		break;
	case kSC4MessageSimIdle:
		DoIdle(message->GetData3());
		break;
	case kSC4MessageSimNewMonth:
		DoMonthlySimulation();
		break;
	case kSC4MessageConnectionsReady:
		areConnectionsReady = true;
		break;
	case kSC4MessageOrdinanceUpdated:
		if (message->GetData2() == 0xe0d0722e && message->GetData3())
		{
			std::list<cRZAutoRefCount<cISC4Lot> > lots;
			for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(), last = powerPlants.end(); it != last; ++it)
			{
				uint32_t plantType;
				// own statement: the binary makes this call before it pushes the other two arguments
				cISCPropertyHolder *properties = (*it).plant->AsPropertyHolder();
				if (cSCPropertyHelp::GetPropertyValue(properties, 0x27812853, plantType) && plantType == 5)
					lots.push_back(gLotManager_00B43D08->GetOccupantLot((*it).plant));
			}
			gDemolition_00B43D00->DemolishLots(1, reinterpret_cast<const std::list<cISC4Lot *> &>(lots), 0, 1, 0, 0, 0, 0);
			cISC4ViewInputControl *tool = gView3DWin_00B43DC4->GetCurrentViewInputControl();
			if (tool && tool->GetID() == 0x88f154fb)
				gView3DWin_00B43DC4->RemoveCurrentViewInputControl(0);
		}
		break;
	case kSC4MessageRemoveOccupant:
		DoOccupantRemoved((cISC4Occupant *)message->GetVoid1());
		break;
	case kSC4MessageInsertOccupant:
		DoOccupantInserted((cISC4Occupant *)message->GetVoid1());
		break;
	case kSC4MessageTypeIngredChangesMade:
		ReadSimulatorTunableValues();
		break;
	case 0xea418d8f:
		if (message->GetData1() == 0)
		{
			cRZAutoRefCount<cISC4NeighborDeal> deal;
			cIGZUnknown *object = message->GetIGZUnknown();
			if (object && object->QueryInterface(0x0773fef1, deal.AsPPVoid()))
			{
				if (deal->GetType() == 0x4773ffe1 || deal->GetType() == 0x4773ffe0)
				{
					step = 4;
					isUpdateNeeded = true;
				}
			}
		}
		break;
	case 0xe8bda2e7:
		if (message->GetIGZUnknown())
		{
			cISC4Lot *lot;
			if (message->GetIGZUnknown()->QueryInterface(0xe818fced, (void **)&lot))
			{
				if (lot->GetState() == 1)
				{
					SC4Rect<int32_t> bounds;
					lot->GetBoundingRect(bounds);
					int x = (bounds.left + bounds.right) / 2;
					int z = (bounds.top + bounds.bottom) / 2;
					if (IsPowered(x, z))
					{
						cISC4Lot *centerLot = gLotManager_00B43D08->GetLot(x, z, 0);
						if (centerLot)
							centerLot->SetHasPower(1);
					}
				}
				lot->Release();
			}
		}
		break;
	}
	return true;
}
#pragma code_seg()
