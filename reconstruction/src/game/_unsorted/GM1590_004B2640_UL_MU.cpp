#include "SC4LoadSave.h"
#include "SC4Point.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PropOccupant.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *g_B43CEC_004B2640;

#pragma code_seg(".text$004B2640")
void cSC4TrafficNetworkMap::InitIntersectionProps(cISC4NetworkOccupant *occupant, IntersectionArray &intersection)
{
	SC4OccupantList found;
	uint32_t x, z;
	occupant->GetOccupiedCell(x, z);
	cISC4OccupantManager *manager = g_B43CEC_004B2640->GetOccupantManager();
	std::vector<cISC4PropOccupant *> &props = intersection.props;
	ReleaseIntersectionProps(props);
	SC4Point<int32_t> cell(x, z);
	manager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(found), &cell, &cell, stoplightFilter, 0xffffffff);
	for (SC4OccupantList::iterator it = found.begin(); it != found.end(); ++it)
	{
		cISC4PropOccupant *prop = 0;
		if ((*it)->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&prop)))
			props.push_back(prop);
	}
	manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(found));
}
#pragma code_seg()
