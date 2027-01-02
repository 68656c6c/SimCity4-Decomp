// Looks for a fire in the square that reaches 100 metres to each side of a location, at any height. Gives the position of the first one and returns whether
// there is one.
#include <list>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cSC4Airplane.h"
#include "cGZAllocatorServiceSTLAllocator.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_00503B50;

extern cISC4City *gCity_00503B50;   // 0x00B43CEC

#pragma code_seg(".text$00503B50")
bool cSC4Airplane::FindFireNearLocation(const cS3DVector3 &location, cS3DVector3 &fire) const
{
	int count = 0;
	OccupantList_00503B50 occupants;
	cS3DVector3 minimum(location.x - 100.0f, -3.402823466e+38F, location.z - 100.0f);
	cS3DVector3 maximum(location.x + 100.0f, 3.402823466e+38F, location.z + 100.0f);
	cRZAutoRefCount<cISC4OccupantManager> manager(gCity_00503B50->GetOccupantManager());
	if (manager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, fireFilter, 0xffffffff))
	{
		count = occupants.size();
		if (count > 0)
			occupants.front()->GetPosition(&fire);
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
	return count > 0;
}
#pragma code_seg()
