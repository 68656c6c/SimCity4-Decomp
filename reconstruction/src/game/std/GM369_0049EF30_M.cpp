#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Occupant.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList;

#pragma code_seg(".text$0049EF30")
void __stdcall ReleaseOccupantList(OccupantList *l)
{
	OccupantList::iterator end = l->end();
	for (OccupantList::iterator n = l->begin(); n != end; ++n)
		(*n)->Release();
	l->clear();
}
#pragma code_seg()
