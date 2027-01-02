#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PowerLineOccupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISC4SimGrid.h"
#include "cISC4ZoneManager.h"
#include "cSC4PowerSimulator.h"

extern cISC4OccupantManager *gOccupantManager_00B43D0C;

bool Bit1_PixelTest(const uint32_t *bits, int32_t width, int32_t x, int32_t z);   // 0x00603DD0
void Bit1_RectSet(uint32_t *bits, int32_t width, const SC4Rect<int32_t> *cells);   // 0x00604180

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList;

#pragma code_seg(".text$006ED6E0")
void cSC4PowerSimulator::UpdateWireBits(const SC4Rect<int32_t> &cells, cISC4Occupant *ignoredOccupant)
{
	SC4Rect<int32_t> bounds;
	OccupantList occupants;
	int32_t margin = wireRadius * 2;
	SC4Point<int32_t> first, last;
	first.x = cells.left - margin;
	first.y = cells.top - margin;
	last.x = cells.right + margin;
	last.y = cells.bottom + margin;
	if (gOccupantManager_00B43D0C->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &first, &last, static_cast<cISC4OccupantFilter *>(0), -1))
	{
		OccupantList::iterator end = occupants.end();
		for (OccupantList::iterator it = occupants.begin(); it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			if (occupant != ignoredOccupant)
			{
				if (occupant->GetType() == 0x278128a0 || occupant->GetType() == 0x2890d4de || occupant->GetType() == 0x990b2ea || occupant->GetType() == 0xc772bf98)
				{
					switch (occupant->GetType())
					{
					case 0x990b2ea:
					{
						cISC4PowerLineOccupant *powerLine;
						if (occupant->QueryInterface(0xc98f3b24, (void **)&powerLine))
						{
							uint32_t x, z;
							powerLine->GetCell(x, z);
							SC4Rect<int32_t> cell;
							cell.left = x;
							cell.right = x;
							cell.top = z;
							cell.bottom = z;
							ExpandRectToIncludeNeighborhood(cell);
							SetWireBits(cell);
							powerLine->Release();
							powerLine = 0;
						}
						break;
					}
					case 0x2890d4de:
					{
						cISC4PowerPoleOccupant *pole;
						if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
						{
							int32_t x, z;
							pole->GetCell(x, z);
							SC4Rect<int32_t> cell;
							cell.left = x;
							cell.right = x;
							cell.top = z;
							cell.bottom = z;
							ExpandRectToIncludeNeighborhood(cell);
							SetWireBits(cell);
							pole->Release();
							pole = 0;
						}
						break;
					}
					case 0xc772bf98:
					{
						cISC4NetworkOccupant *network = 0;
						if (occupant->QueryInterface(0xa821ef94, (void **)&network))
						{
							if (network->GetNetworkFlag() & 0x40000)
							{
								uint32_t x, z;
								network->GetOccupiedCell(x, z);
								SC4Rect<int32_t> cell;
								cell.left = x;
								cell.right = x;
								cell.top = z;
								cell.bottom = z;
								SetWireBits(cell);
							}
							network->Release();
						}
						break;
					}
					default:
					{
						occupant->GetBoundingCityCells(bounds);
						ExpandRectToIncludeNeighborhood(bounds);
						SetWireBits(bounds);
						break;
					}
					}
				}
			}
			occupant->Release();
		}
	}
	int32_t width = city->CellCountX();
	int32_t x, z;
	for (x = cells.left; (uint32_t)x <= (uint32_t)cells.right; ++x)
	{
		for (z = cells.top; (uint32_t)z <= (uint32_t)cells.bottom; ++z)
		{
			if ((int8_t)zoneManager->GetZoneType(x, z))   // only the low byte is tested
			{
				GetNeighborhoodOfPoint(x, z, bounds);
				SC4Rect<int32_t> neighborhood;
				neighborhood = bounds;
				Bit1_RectSet(wireBits, city->CellCountX(), &neighborhood);
			}
		}
	}
	for (x = cells.left; (uint32_t)x <= (uint32_t)cells.right; ++x)
	{
		for (z = cells.top; (uint32_t)z <= (uint32_t)cells.bottom; ++z)
		{
			bool isWired = Bit1_PixelTest(wireBits, width, x, z);
			bool isPowered = Bit1_PixelTest(poweredBits, width, x, z);
			uint8_t value;
			if (isWired)
				value = isPowered ? 2 : 1;
			else
				value = 0;
			poweredGrid->SetTractValue(x, z, value);
		}
	}
}
#pragma code_seg()
