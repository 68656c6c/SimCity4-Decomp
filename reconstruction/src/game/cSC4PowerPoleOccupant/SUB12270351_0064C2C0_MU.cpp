#include "cSC4PowerPoleOccupant.h"

// A wall from the edge between two corners of the floor down to the lowest corner of the cell.
#pragma code_seg(".text$0064C2C0")
void cSC4PowerPoleOccupant::AddWallQuad(uint32_t first, uint32_t second, std::vector<sVF_V3F_C4UB_T2F> &wall)
{
	wall.clear();
	sVF_V3F_C4UB_T2F vertex = floorVertices[first];
	vertex.u = 0.0f;
	vertex.v = 0.0f;
	vertex.blue = vertex.green = vertex.red = 0xff;
	wall.push_back(vertex);
	vertex.y = baseHeight;
	vertex.u = 0.0f;
	vertex.v = (floorVertices[first].y - baseHeight) * 0.0625f;
	vertex.blue = vertex.green = vertex.red = 0xff;
	wall.push_back(vertex);
	vertex = floorVertices[second];
	vertex.y = baseHeight;
	vertex.u = 1.0f;
	vertex.v = (floorVertices[second].y - baseHeight) * 0.0625f;
	vertex.blue = vertex.green = vertex.red = 0xff;
	wall.push_back(vertex);
	vertex = floorVertices[second];
	vertex.u = 1.0f;
	vertex.v = 0.0f;
	vertex.blue = vertex.green = vertex.red = 0xff;
	wall.push_back(vertex);
}
#pragma code_seg()
