#include <string.h>
#include "cISC4NetworkOccupant.h"
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

// The terrain vertices at the corners of a cell, starting at its origin and going along z first.
inline void GetCornerVertices(int vertexCountX, int x, int z, int &corner0, int &corner1, int &corner2, int &corner3)
{
	corner0 = vertexCountX * z + x;
	corner1 = corner0 + vertexCountX;
	corner2 = corner1 + 1;
	corner3 = corner0 + 1;
}

extern int gNetworkFlags_00624FD0[];   // 0x00AA835C

// Places one cell of a network with corners that follow the terrain, and releases the occupants this created.
#pragma code_seg(".text$00624FD0")
void cSC4NetworkTool::PlaceNetworkOccupantById(int32_t x, int32_t z, uint32_t occupantId, bool usable, int32_t networkType)
{
	cSC4NetworkCellInfo cell;
	cell.x = x;
	cell.z = z;
	cell.networkFlags = gNetworkFlags_00624FD0[networkType];
	cell.isNew = false;
	memset(cell.heights, 0, sizeof(cell.heights));
	GetCornerVertices(vertexCountX, x, z, cell.vertices[0], cell.vertices[1], cell.vertices[2], cell.vertices[3]);
	for (int i = 0; i < 4; i++)
	{
		cell.heights[i] = GetNetworkHeightForTerrainHeight(terrain->GetAltitude(cell.vertices[i]));
		cell.allowedHeights[i].low = cell.heights[i] - placementParams.newTolerance;
		cell.allowedHeights[i].high = cell.heights[i] + placementParams.newTolerance;
	}
	tSolvedCell solved;
	solved.pieceId = occupantId;
	solved.rotation = 2;
	solved.cellKey = 0;
	bool wasPlacing = isPlacing;
	isPlacing = true;
	std::list<cISC4NetworkOccupant *> occupants;
	InsertNetworkOccupant(cell, solved, &occupants);
	std::list<cISC4NetworkOccupant *>::iterator end = occupants.end();
	for (std::list<cISC4NetworkOccupant *>::iterator it = occupants.begin(); it != end; ++it)
	{
		cISC4NetworkOccupant *occupant = *it;
		if (usable)
		{
			occupant->SetUsable(true);
			occupant->ClearNetworkFlag(0x4000);
		}
		occupant->Release();
	}
	isPlacing = wasPlacing;
}
#pragma code_seg()
