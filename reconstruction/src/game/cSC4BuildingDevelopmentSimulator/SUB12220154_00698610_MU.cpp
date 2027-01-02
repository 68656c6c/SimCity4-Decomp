#include <list>
#include <math.h>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4Lot.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"
#include "cISTETerrain.h"
#include "SC4CellRegion.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma intrinsic(atan)
typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList_00698610;
extern cISC4Demolition *gDemolition;   // 0x00B43D00
extern cISC4BudgetSimulator *gBudgetSimulator;   // 0x00B43D64

#pragma code_seg(".text$00698610")
void cSC4BuildingDevelopmentSimulator::DoTerrainChanged(const SC4Rect<int32_t> &cells, uint32_t reason)
{
	if (cells.top > cells.bottom || cells.left > cells.right)
		return;
	if (reason != 3 && reason != 1 && reason != 2) {
		LotList_00698610 lots;
		lotManager->GetLotsInCellRect(reinterpret_cast<std::list<cISC4Lot *> &>(lots), cells.left, cells.top, cells.right, cells.bottom, false);
		for (LotList_00698610::iterator it = lots.begin(); it != lots.end(); ++it)
			lotDeveloper->UpdateLotElements(*it, reason);
	} else {
		bool pay = reason == 1 || reason == 2;
		LotList_00698610 demolished;
		LotList_00698610 lots;
		lotManager->GetLotsInCellRect(reinterpret_cast<std::list<cISC4Lot *> &>(lots), cells.left, cells.top, cells.right, cells.bottom, false);
		SC4CellRegion<int32_t> region(cells, false);
		for (LotList_00698610::iterator it = lots.begin(); it != lots.end(); ++it) {
			cISC4Lot *lot = *it;
			cS3DVector3 center;
			lot->GetCenter(&center.x);
			float altitude = center.y;
			float ground = terrain->GetAltitude(center.x, center.z);
			float difference = ground - altitude;
			SC4Rect<int32_t> bounds;
			lot->GetBoundingRect(bounds);
			bool tooUneven = difference < -1.0f || difference > 2.0f;
			if (!tooUneven) {
				float oldSlope = lot->GetSlopeAtTimeOfConstruction();
				float slope = lotDeveloper->GetLotSlope(lot, false);
				float scale = 1.0f / city->CellWidthX();
				tooUneven = static_cast<float>(atan(slope * scale)) - static_cast<float>(atan(scale * oldSlope)) > 0.08726647f;   // 5 degrees
			}
			if (tooUneven) {
				if (lot->IsInDemolishableState()) {
					demolished.push_back(cRZAutoRefCount<cISC4Lot>(lot));
				} else {
					SC4Rect<int32_t> lotCells;
					lot->GetBoundingRect(lotCells);
					SC4CellRegion<int32_t> occupied(lotCells, true);
					zoneManager->PlaceZone(occupied, 0, true, pay, false, true, true, 0, 0, 0);
				}
			} else
				lotDeveloper->UpdateLotElements(lot, reason);
		}
		int64_t cost = 0;
		gDemolition->DemolishLots(true, reinterpret_cast<const std::list<cISC4Lot *> &>(demolished), 0, true, true, 0, &cost, 0);
		if (pay && cost > 0) {
			cISC4BudgetSimulator *budget = gBudgetSimulator;
			int64_t funds = budget->GetTotalFunds() - cost;
			budget->SetTotalFunds(funds);
		}
	}
}
#pragma code_seg()
