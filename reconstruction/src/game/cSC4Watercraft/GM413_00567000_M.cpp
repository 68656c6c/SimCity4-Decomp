// Fills the list of travel points up to ten entries: from the route to a neighbor city, from the ferry route, or by
// looking for a navigable neighbour cell without another boat. At the first blocked direction it drops the last five or
// three points, or all of them if there are at most three, and tries again (up to 15 times).
#include <vector>
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISTESurfaceWater.h"
#include "cSC4Watercraft.h"

// The bit of a direction in TravelPoint::triedDirections.
inline unsigned char DirectionBit(unsigned char direction) { return 1 << direction; }
class cSC4WatercraftManager
{
public:
	cSC4Watercraft *CollisionDetection(cSC4Watercraft *boat, cS3DVector3 offset, float scale);   // 0x005690D0, the boat it would hit
};
extern cISC4City *DAT_00b43cec;
extern cISTESurfaceWater *DAT_00b43cf0;
extern cSC4WatercraftManager *DAT_00b43d50;

// codegen-only: the bodies of this function and of Assist_DirIntoCell() have to be visible to Engine_AIPickLocation(). The program calls
// the copy at 0x00566F60, which has a source of its own. The result can be negative (direction 0, attempt 2): then no bit is set and
// Assist_DirIntoCell() does not move.
inline void cSC4Watercraft::Assist_PickNewDir(int32_t attempt, int32_t current, int32_t &picked)
{
	switch (attempt)
	{
	case 0: picked = current; break;
	case 1: picked = current + 1; break;
	case 2: picked = current - 1; break;
	case 3: picked = current + 2; break;
	case 4: picked = current - 2; break;
	case 5: picked = current + 3; break;
	case 6: picked = current - 3; break;
	case 7: picked = current + 4; break;
	}
	picked = picked % 8;
}

#pragma code_seg(".text$00567000")
void cSC4Watercraft::Assist_DirIntoCell(int32_t cellDirection, int32_t &x, int32_t &z)
{
	switch (cellDirection)
	{
	case 0:
		--x;
		--z;
		return;
	case 2:
		++x;
	case 1:
		--z;
		return;
	case 3:
		++x;
		return;
	case 4:
		++x;
		++z;
		return;
	case 6:
		--x;
	case 5:
		++z;
		return;
	case 7:
		--x;
	default:
		return;
	}
}
#pragma code_seg(".text$00570620")
bool cSC4Watercraft::Engine_AIPickLocation()
{
	int32_t picked = -1;
	int32_t attempt = 0;
	int32_t current, x, z;
	bool isFirst;
	do
	{
		++attempt;
		isFirst = true;
		if (travelPoints.size() < 1)
		{
			current = Assist_PickInitialDir();
			DAT_00b43cec->PositionToCell(position.x, position.z, x, z);
		}
		else
		{
			current = travelPoints.back().direction;
			x = travelPoints.back().x;
			z = travelPoints.back().z;
		}
		if (x < 0 || x >= DAT_00b43cec->CellCountX() || z < 0 || z >= DAT_00b43cec->CellCountZ())
		{
			break;
		}
		int32_t missing = 10 - travelPoints.size();
		for (int32_t j = 0; j < missing; j++)
		{
			if (usesNbrRoute)
			{
				cSC4CompressedRouteReader::UncompressedData step;
				if (nbrRoute.GetNext(step))
				{
					TravelPoint point;
					point.x = step.x;
					point.z = step.z;
					point.triedDirections = 0;
					point.direction = -1;
					travelPoints.push_back(point);
				}
				else
				{
					PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
				}
			}
			else
			{
				if (currentRoute.active)
				{
					if (!currentRoute.routeStarted)
					{
						currentRoute.routeStarted = true;
						for (int32_t k = 0; k < currentRoute.cellsRead; k++)
						{
							cSC4CompressedRouteReader::UncompressedData skip;
							ferryRoute.GetNext(skip);
						}
					}
					cSC4CompressedRouteReader::UncompressedData step;
					if (ferryRoute.GetNext(step))
					{
						TravelPoint point;
						point.x = step.x;
						point.z = step.z;
						point.triedDirections = 0;
						point.direction = -1;
						travelPoints.push_back(point);
						currentRoute.cellsRead++;
					}
					else
					{
						if (travelPoints.size() == 0 && isFirst)
						{
							return false;
						}
					}
				}
				else
				{
					int32_t boatSize;   // as BoatSize() gives it
					if (AsOccupant()->IsOccupantGroup(0x4414))
					{
						boatSize = 3;
					}
					else
					{
						boatSize = AsOccupant()->IsOccupantGroup(0x4413) ? 2 : 1;
					}
					int32_t i;
					for (i = 0; i < 8; i++)
					{
						Assist_PickNewDir(i, current, picked);
						if (current == (picked + 4) % 8)
						{
							continue;
						}
						if (!travelPoints.empty())
						{
							// three bytes and "> 0": the binary compares the byte without sign (ja at 0x00570953)
							unsigned char tried = travelPoints.back().triedDirections;
							unsigned char mask = DirectionBit(picked);
							unsigned char visited = tried & mask;
							if (visited > 0)
							{
								continue;
							}
						}
						// read before the two calls, 0x00570961
						cSC4WatercraftManager* manager = DAT_00b43d50;
						int32_t nx = x;
						int32_t nz = z;
						Assist_DirIntoCell(picked, nx, nz);
						if (DAT_00b43cf0->IsNavigable(nx, nz, boatSize, 0) &&
						manager->CollisionDetection(this, cS3DVector3(0, 0, 0), (float)boatSize) == 0)
						{
							TravelPoint point;
							point.x = x = nx;
							point.z = z = nz;
							point.direction = current = picked;
							point.triedDirections = 0;
							travelPoints.push_back(point);
							goto nextPoint;
						}
						if (isFirst)
						{
							isFirst = false;
							if (travelPoints.size() > 5)
							{
								travelPoints.pop_back();
								travelPoints.pop_back();
								travelPoints.pop_back();
								travelPoints.pop_back();
								travelPoints.pop_back();
							}
							else
							{
								if (travelPoints.size() > 3)
								{
									travelPoints.pop_back();
									travelPoints.pop_back();
									travelPoints.pop_back();
								}
								else
								{
									travelPoints.clear();
								}
							}
							if (!travelPoints.empty())
							{
								travelPoints.back().triedDirections |= DirectionBit(travelPoints.back().direction);
								// [size() - 1], not back(): the binary computes the size, 0x00570AA7
								x = travelPoints[travelPoints.size() - 1].x;
								z = travelPoints[travelPoints.size() - 1].z;
							}
							goto nextPoint;
						}
					}
					if (isFirst)
					{
						return false;
					}
				}
			}
		nextPoint:
			;
		}
		if (isFirst)
		{
			return true;
		}
	}
	while (attempt < 15);
	return true;
}

#pragma code_seg()
