#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cSC4PowerSimulator.h"

extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006EB280")
// The cell of the connection, moved into the city.
void cSC4PowerSimulator::get_connection_cell(const cISC4NeighborConnection *connection, int32_t &cellX, int32_t &cellZ)
{
	if (connection)
	{
		int32_t lastX = gCity_00B43CEC->CellCountX() - 1;
		int32_t lastZ = gCity_00B43CEC->CellCountZ() - 1;
		connection->GetConnectionCell(cellX, cellZ);
		if (cellX < 0)
			cellX = 0;
		if (cellZ < 0)
			cellZ = 0;
		if (cellX > lastX)
			cellX = lastX;
		if (cellZ > lastZ)
			cellZ = lastZ;
	}
}
#pragma code_seg()
