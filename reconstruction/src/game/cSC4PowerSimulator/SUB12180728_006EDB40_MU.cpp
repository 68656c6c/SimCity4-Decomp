#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cISC4NeighborsSimulator.h"
#include "cSC4PowerSimulator.h"

extern cISC4City *gCity_00B43CEC;

void Bit1_PixelSet(uint32_t *bits, int32_t width, int32_t x, int32_t z);   // 0x00603DA0

typedef std::list<cRZAutoRefCount<cISC4NeighborConnection>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborConnection> > > ConnectionList;

#pragma code_seg(".text$006EDB40")
bool cSC4PowerSimulator::IsNeighborConnectedToCurrentGrid(cISC4RegionalCity *neighbor, bool setVisited, bool setPowered)
{
	ConnectionList connections;
	neighborsSimulator->GetConnectionsOfTypeToCity(4, neighbor, reinterpret_cast<std::list<cRZAutoRefCount<cISC4NeighborConnection> > &>(connections));
	int32_t x;
	for (ConnectionList::iterator it = connections.begin(); it != connections.end(); ++it)
	{
		cISC4NeighborConnection *connection = *it;
		int32_t z;
		if (connection)
		{
			int32_t lastX = gCity_00B43CEC->CellCountX() - 1;
			int32_t lastZ = gCity_00B43CEC->CellCountZ() - 1;
			connection->GetConnectionCell(x, z);
			if (x < 0)
				x = 0;
			if (z < 0)
				z = 0;
			if (x > lastX)
				x = lastX;
			if (z > lastZ)
				z = lastZ;
		}
		if (IsCellInCurrentGrid(x, z))
		{
			if (setVisited)
				(*it)->SetVisitedThisCycle(true);
			if (setPowered)
				Bit1_PixelSet(newPoweredBits, city->CellCountX(), x, z);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
