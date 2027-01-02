#include <list>
#include <new>
#include <stddef.h>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PowerLineOccupant.h"
#include "cRZAutoRefCount.h"
#include "cSC4PowerPoleOccupant.h"
#include "cSC4PowerSimulator.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList;
extern cISC4OccupantManager *gOccupantManager_00B43D0C;

#pragma code_seg(".text$006EDDA0")
void cSC4PowerSimulator::DoTerrainHeightsChanged(int32_t *firstCell, int32_t *lastCell)
{
	cRZAutoRefCount<cISC4OccupantManager> manager(gOccupantManager_00B43D0C);
	OccupantList occupants;
	if (manager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<SC4Point<int32_t> *>(firstCell), reinterpret_cast<SC4Point<int32_t> *>(lastCell), static_cast<cISC4OccupantFilter *>(0), -1))
	{
		OccupantList::iterator end = occupants.end();
		for (OccupantList::iterator it = occupants.begin(); it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			cISC4PowerPoleOccupant *pole;
			if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
			{
				bool inside = false;
				int x, z;
				pole->GetCell(x, z);
				if (x >= firstCell[0] && x <= lastCell[0] && z >= firstCell[1] && z <= lastCell[1])
				{
					pole->BreakAllConnectionsAtDestination(true);
					inside = true;
				}
				pole->Release();
				if (inside)
					manager->RemoveOccupant(occupant, 1, 0);
			}
		}
	}
	std::list<cISC4PowerLineOccupant *> lines;
	OccupantList::iterator end = occupants.end();
	for (OccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		cISC4PowerLineOccupant *line;
		if (occupant->QueryInterface(0xc98f3b24, (void **)&line))
		{
			cISC4PowerPoleOccupant *first, *second;
			bool isPrimary;
			line->GetConnectedPoles(first, second, isPrimary);
			bool known = false;
			if (first && second)
			{
				for (std::list<cISC4PowerLineOccupant *>::iterator other = lines.begin(); other != lines.end(); ++other)
				{
					cISC4PowerPoleOccupant *otherFirst, *otherSecond;
					bool isOtherPrimary;
					(*other)->GetConnectedPoles(otherFirst, otherSecond, isOtherPrimary);
					if (otherFirst)
						otherFirst->Release();
					if (otherSecond)
						otherSecond->Release();
					if (first == otherFirst && second == otherSecond && otherFirst && otherSecond)
					{
						known = true;
						break;
					}
				}
				if (!known)
					lines.push_back(line);
			}
			if (first)
				first->Release();
			if (second)
				second->Release();
			if (known)
				line->Release();
		}
		occupant->Release();
	}
	for (std::list<cISC4PowerLineOccupant *>::iterator line = lines.begin(); line != lines.end(); ++line)
	{
		cISC4PowerPoleOccupant *first, *second;
		bool isPrimary;
		(*line)->GetConnectedPoles(first, second, isPrimary);
		(*line)->Release();
		static_cast<cSC4PowerPoleOccupant *>(first)->RemoveConnection(static_cast<cSC4PowerPoleOccupant *>(second), false);
		if (first)
			first->Release();
		if (second)
			second->Release();
	}
}
#pragma code_seg()
