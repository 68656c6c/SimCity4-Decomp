#include <math.h>
#include <vector>
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISTETerrain.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4CompressedRouteReader.h"

extern cISTETerrain *DAT_00b43cf4_0056F510;
extern cISC4City *DAT_00b43cec_0056F510;
extern float DAT_00b22a80_0056F510;   // fill value of an unset vector component

class cSC4Watercraft_0056F510
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual float vfn_0x44();   // a third of the distance from the occupant at which the route is taken up

	void SetNbrRouteData(std::vector<uint8_t> newRoute, cISC4Occupant *occupant);

	char pad_0x004[0x318 - 0x4];
	cRZAutoRefCount<cISC4Occupant> routeOccupant;   // +0x318
	std::vector<uint8_t> routeData;                 // +0x31c
	cSC4CompressedRouteReader sharedRoute;          // +0x328
	bool useSharedRoute;                            // +0x340
};

#pragma code_seg(".text$0056F510")
// Skips the cells of the route that are close to the occupant.
void cSC4Watercraft_0056F510::SetNbrRouteData(std::vector<uint8_t> newRoute, cISC4Occupant *occupant)
{
	routeOccupant = occupant;
	useSharedRoute = true;
	routeData = newRoute;
	sharedRoute.SetData(&routeData);
	float limit = vfn_0x44() * 3.0f;
	while (routeOccupant)
	{
		cSC4CompressedRouteReader::UncompressedData cell;
		if (!sharedRoute.GetNext(cell))
			break;
		cS3DVector3 occupantPosition(DAT_00b22a80_0056F510);
		cS3DVector3 position(0, DAT_00b43cf4_0056F510->GetSeaLevel(), 0);
		routeOccupant->GetPosition(&occupantPosition);
		DAT_00b43cec_0056F510->CellCenterToPosition(cell.x, cell.z, position.x, position.z);
		float dx = position.x - occupantPosition.x;
		float dy = position.y - occupantPosition.y;
		float dz = position.z - occupantPosition.z;
		if ((float)sqrt((double)(dz * dz + dy * dy + dx * dx)) > limit)
			break;
	}
}
