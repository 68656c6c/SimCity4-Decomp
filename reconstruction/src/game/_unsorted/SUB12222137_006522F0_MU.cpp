#include <list>
#include <new>
#include <vector>
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "SC4Rect.h"
#include "cSC4PowerPoleOccupant.h"

struct tCell_006522F0 { int x, z; };
typedef std::vector<SC4Point<uint32_t> > tCellPath;

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList_006522F0;

class cISC4OccupantManager_006522F0
{
public:
	virtual void vfn_0x00_006522F0(); virtual void vfn_0x04_006522F0(); virtual void vfn_0x08_006522F0(); virtual void vfn_0x0c_006522F0(); virtual void vfn_0x10_006522F0(); virtual void vfn_0x14_006522F0();
	virtual void vfn_0x18_006522F0(); virtual void vfn_0x1c_006522F0(); virtual void vfn_0x20_006522F0(); virtual void vfn_0x24_006522F0(); virtual void vfn_0x28_006522F0(); virtual void vfn_0x2c_006522F0();
	virtual void vfn_0x30_006522F0(); virtual void vfn_0x34_006522F0(); virtual void vfn_0x38_006522F0(); virtual void vfn_0x3c_006522F0(); virtual void vfn_0x40_006522F0(); virtual void vfn_0x44_006522F0();
	virtual void vfn_0x48_006522F0();
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x4c
	virtual void vfn_0x50_006522F0();
	virtual void UpdateOccupant(cISC4Occupant *occupant, int flags, int unknown);   // +0x54
	virtual void vfn_0x58_006522F0(); virtual void vfn_0x5c_006522F0(); virtual void vfn_0x60_006522F0(); virtual void vfn_0x64_006522F0(); virtual void vfn_0x68_006522F0(); virtual void vfn_0x6c_006522F0();
	virtual void vfn_0x70_006522F0(); virtual void vfn_0x74_006522F0(); virtual void vfn_0x78_006522F0(); virtual void vfn_0x7c_006522F0(); virtual void vfn_0x80_006522F0(); virtual void vfn_0x84_006522F0();
	virtual void vfn_0x88_006522F0(); virtual void vfn_0x8c_006522F0(); virtual void vfn_0x90_006522F0(); virtual void vfn_0x94_006522F0(); virtual void vfn_0x98_006522F0(); virtual void vfn_0x9c_006522F0();
	virtual void GetOccupants(tOccupantList_006522F0 &occupants, const tCell_006522F0 *first, const tCell_006522F0 *last, int filter, int flags);   // +0xa0
};
extern cISC4OccupantManager_006522F0 *DAT_00b43d0c_006522F0;

class cSC4PowerLineTool_006522F0
{
public:
	virtual void vfn_0x00_006522F0(); virtual void vfn_0x04_006522F0(); virtual void vfn_0x08_006522F0(); virtual void vfn_0x0c_006522F0(); virtual void vfn_0x10_006522F0(); virtual void vfn_0x14_006522F0();
	virtual void vfn_0x18_006522F0(); virtual void vfn_0x1c_006522F0(); virtual void vfn_0x20_006522F0(); virtual void vfn_0x24_006522F0();
	virtual void UpdateOnZoneChange(SC4Rect<int32_t> area, uint32_t zoneType); // +0x28
	void ReplaceWire_006522F0(SC4Rect<int32_t> area, int start, int end, int step, tCellPath &path, cISC4PowerPoleOccupant *from, cISC4PowerPoleOccupant *to);   // 0x006520C0

	char pad_0x04[0x50 - 4];
	bool field_0x50;
};

#pragma code_seg(".text$006522F0")
void cSC4PowerLineTool_006522F0::UpdateOnZoneChange(SC4Rect<int32_t> area, uint32_t zoneType)
{
	if (zoneType == 0)
		return;

	field_0x50 = true;
	tCell_006522F0 lastCell;
	tCell_006522F0 firstCell;
	firstCell.x = area.left;
	firstCell.z = area.top;
	lastCell.x = area.right;
	lastCell.z = area.bottom;
	std::list<cISC4PowerLineOccupant *> wires;
	std::list<cSC4PowerPoleOccupant *> poles;
	tOccupantList_006522F0 occupants;
	occupants.clear();
	cISC4OccupantManager_006522F0 *occupantManager = DAT_00b43d0c_006522F0;
	occupantManager->GetOccupants(occupants, &firstCell, &lastCell, 0, -1);

	for (tOccupantList_006522F0::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		cSC4PowerPoleOccupant *pole = 0;
		if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
		{
			cS3DVector3 position;
			occupant->GetPosition(&position);
			int cellX, cellZ;
			DAT_00b43d0c_006522F0->PositionToCell(position.x, position.z, &cellX, &cellZ);
			if (cellX >= area.left && cellX <= area.right && cellZ >= area.top && cellZ <= area.bottom)
			{
				int count = pole->GetNumberOfConnections();
				for (int i = 0; i < count; ++i)
				{
					tCellPath path;
					pole->GetWireCells(i, path);
					int cellCount = path.size();
					if (cellCount > 1)
					{
						int start, end, step;
						if (path[0].x == cellX && path[0].y == cellZ)
						{
							start = 1;
							end = cellCount;
							step = 1;
						}
						else
						{
							start = cellCount - 1;
							end = 0;
							step = -1;
						}
						ReplaceWire_006522F0(area, start, end, step, path, pole, pole->GetConnectionOccupant(i));
					}
				}
				poles.push_back(pole);
			}
			else
			{
				pole->Release();
			}
		}
		else
		{
			cISC4PowerLineOccupant *wire = 0;
			if (occupant->QueryInterface(0xc98f3b24, (void **)&wire))
			{
				cISC4PowerPoleOccupant *first;
				cISC4PowerPoleOccupant *second;
				bool isPrimary;
				wire->GetConnectedPoles(first, second, isPrimary);
				// one wire of each pair of poles is enough
				bool isNew = true;
				for (std::list<cISC4PowerLineOccupant *>::iterator other = wires.begin(); other != wires.end(); ++other)
				{
					cISC4PowerPoleOccupant *otherFirst;
					cISC4PowerPoleOccupant *otherSecond;
					(*other)->GetConnectedPoles(otherFirst, otherSecond, isPrimary);
					if (otherFirst)
						otherFirst->Release();
					if (otherSecond)
						otherSecond->Release();
					if (first == otherFirst || second == otherFirst || first == otherSecond || second == otherSecond)
					{
						isNew = false;
						break;
					}
				}
				if (isNew)
					wires.push_back(wire);
				else
					wire->Release();
				if (first)
					first->Release();
				if (second)
					second->Release();
			}
		}
		occupant->Release();
	}

	for (std::list<cISC4PowerLineOccupant *>::iterator it = wires.begin(); it != wires.end(); ++it)
	{
		cISC4PowerLineOccupant *wire = *it;
		cISC4PowerPoleOccupant *first;
		cISC4PowerPoleOccupant *second;
		bool isPrimary;
		wire->GetConnectedPoles(first, second, isPrimary);
		if (first && second)
		{
			for (std::list<cSC4PowerPoleOccupant *>::iterator pole = poles.begin(); pole != poles.end(); ++pole)
			{
				if (first == *pole || second == *pole)
					goto release;
			}
			tCellPath path;
			// The original copies both pointers before this call, uses the copies for
			// RemoveConnection and reads the variables again for ReplaceWire_006522F0.
			cSC4PowerPoleOccupant *from = static_cast<cSC4PowerPoleOccupant *>(first);
			cSC4PowerPoleOccupant *to = static_cast<cSC4PowerPoleOccupant *>(second);
			from->GetWireCellsToPole(to, path);
			int cellCount = path.size();
			if (cellCount > 1)
			{
				uint32_t cellX, cellZ;
				wire->GetCell(cellX, cellZ);
				for (int i = 0; i < cellCount; ++i)
				{
					if (path[i].x == cellX && path[i].y == cellZ)
					{
						from->RemoveConnection(to, false);
						to->RemoveConnection(from, false);
						ReplaceWire_006522F0(area, i, cellCount, 1, path, first, second);
						ReplaceWire_006522F0(area, i, cellCount, -1, path, second, first);
						break;
					}
				}
			}
		}
	release:
		if (first)
			first->Release();
		if (second)
			second->Release();
		wire->Release();
	}

	for (std::list<cSC4PowerPoleOccupant *>::iterator it = poles.begin(); it != poles.end(); ++it)
	{
		cSC4PowerPoleOccupant *pole = *it;
		pole->BreakAllConnectionsAtDestination(true);
		occupantManager->UpdateOccupant(pole, 1, 0);
		pole->Release();
	}
}
#pragma code_seg()
