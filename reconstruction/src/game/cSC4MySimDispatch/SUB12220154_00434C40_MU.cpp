#include <list>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cISC4Region.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern cISC4App *DAT_00b43c94_00434C40;
extern cISC4City *DAT_00b43cec_00434C40;
extern int DAT_00b07dd0_00434C40[13];
typedef std::list<cRZAutoRefCount<cISC4NeighborConnection>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborConnection> > > ConnectionList_00434C40;

struct NeighborLocation_00434C40 { int pad_0x0; float x, z; int cellX, cellZ; int cityX, cityZ; char done; };
struct cSC4MySimDispatch_00434C40 { char updateNeighborLocation(int n, NeighborLocation_00434C40 *location); };

#pragma code_seg(".text$00434C40")
char cSC4MySimDispatch_00434C40::updateNeighborLocation(int n, NeighborLocation_00434C40 *location)
{
	if (location->done == 0)
	{
		int *city = reinterpret_cast<int *>(DAT_00b43c94_00434C40->GetRegion()->GetCity(location->cityX, location->cityZ));
		if (city && *city)
		{
			ConnectionList_00434C40 connections;
			while (!connections.empty())
			{
				cISC4NeighborConnection *connection = connections.front();
				bool found = false;
				for (int i = 0; i < 13 && !found; ++i)
					found = DAT_00b07dd0_00434C40[i] == connection->GetType();
				if (found && --n == 0)
				{
					if (!connection)
						break;
					connection->GetConnectionCell(location->cellX, location->cellZ);
					if (location->cellX < 0)
						location->cellX = 0;
					if (location->cellZ < 0)
						location->cellZ = 0;
					if (location->cellX >= DAT_00b43cec_00434C40->CellCountX())
						location->cellX = DAT_00b43cec_00434C40->CellCountX() - 1;
					if (location->cellZ >= DAT_00b43cec_00434C40->CellCountZ())
						location->cellZ = DAT_00b43cec_00434C40->CellCountZ() - 1;
					location->x = (float)(location->cellX << 4);
					location->z = (float)(location->cellZ << 4);
					return 1;
				}
				connections.pop_front();
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
