#include "cSC4Lot.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PropOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cS3DVector3.h"
#include "SC4LoadSave.h"
#include "SC4Point.h"

extern cISC4OccupantManager *DAT_00b43d0c;
extern cISC4City *DAT_00b43cec;
extern cISC4TrafficNetworkMap *DAT_00b43d54;
extern int32_t DAT_00ab18f4[4];   // x of the four neighbors of a cell
extern int32_t DAT_00ab1904[4];   // z of them

#pragma code_seg(".text$006C15D0")
// True if a cell next to the last prop of the types 0x2C520000 and 0x2C530000 has a network with one of the flags 0x449 and without the flag
// 0x200000; each such prop sets the result to false again. Also true if the lot has no such prop.
bool cSC4Lot::CalculateFerryTerminalRoadAccess()
{
	bool hasAccess = true;
	SC4OccupantList props;
	SC4Point<int32_t> first;
	SC4Point<int32_t> last;
	first.x = mCells.left;
	first.y = mCells.top;
	last.x = mCells.right;
	last.y = mCells.bottom;
	DAT_00b43d0c->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(props), &first, &last, 0xa823821e, -1);
	SC4OccupantList::iterator end = props.end();
	for (SC4OccupantList::iterator it = props.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		cISC4PropOccupant *prop = 0;
		if (occupant->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&prop)))
		{
			uint32_t type = prop->GetPropType();
			if (type == 0x2c520000 || type == 0x2c530000)
			{
				cS3DVector3 position;
				occupant->GetPosition(&position);
				int32_t cellX, cellZ;
				DAT_00b43cec->PositionToCell(position.x, position.z, cellX, cellZ);
				cISC4TrafficNetworkMap *networkMap = DAT_00b43d54;
				hasAccess = false;
				for (int32_t i = 0; i < 4; i++)
				{
					cISC4NetworkOccupant *network = networkMap->FindNetworkOccupant(DAT_00ab18f4[i] + cellX, DAT_00ab1904[i] + cellZ, 0x449, true);
					if (network && !network->HasNetworkFlag(0x200000))
						hasAccess = true;
				}
			}
		}
		occupant->Release();
		if (prop)
			prop->Release();
	}
	return hasAccess;
}
#pragma code_seg()
