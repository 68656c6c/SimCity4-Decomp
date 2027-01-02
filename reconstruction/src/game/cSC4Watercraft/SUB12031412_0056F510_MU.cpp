#include <math.h>
#include <vector>
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISTETerrain.h"
#include "cSC4Watercraft.h"

extern cISTETerrain *DAT_00b43cf4_0056F510;
extern cISC4City *DAT_00b43cec_0056F510;
extern float DAT_00b22a80_0056F510;   // fill value of an unset vector component

#pragma code_seg(".text$0056F510")
// Skips the cells of the route that are closer to the pier than three times the radius of the boat.
void cSC4Watercraft::SetNbrRouteData(std::vector<uint8_t> newRoute, cISC4Occupant *pier)
{
	nbrPier = pier;
	usesNbrRoute = true;
	nbrRouteData = newRoute;
	nbrRoute.SetData(&nbrRouteData);
	float limit = GetRadius() * 3.0f;
	while (nbrPier) {
		cSC4CompressedRouteReader::UncompressedData cell;
		if (!nbrRoute.GetNext(cell))
			break;
		cS3DVector3 pierPosition(DAT_00b22a80_0056F510);
		cS3DVector3 cellPosition(0, DAT_00b43cf4_0056F510->GetSeaLevel(), 0);
		nbrPier->GetPosition(&pierPosition);
		DAT_00b43cec_0056F510->CellCenterToPosition(cell.x, cell.z, cellPosition.x, cellPosition.z);
		float dx = cellPosition.x - pierPosition.x;
		float dy = cellPosition.y - pierPosition.y;
		float dz = cellPosition.z - pierPosition.z;
		if ((float)sqrt((double)(dz * dz + dy * dy + dx * dx)) > limit)
			break;
	}
}
