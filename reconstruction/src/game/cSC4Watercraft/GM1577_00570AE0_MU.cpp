#include "cISC4City.h"
#include "cRZString.h"
#include "cSC4Watercraft.h"

// TODO(layout): only the two fields that are used here. They are the numbers of entries in two hash maps (built by 0x00574860): the ferry
// stations and the harbors of the marina boats.
class cSC4WatercraftManager
{
public:
	char pad_0x000[0xa9c];
	int32_t ferryStationCount;
	char pad_0xaa0[0xac4 - 0xaa0];
	int32_t harborCount;
};
extern cISC4City *g_city_b43cec_00570AE0;

#pragma code_seg(".text$00570AE0")
cRZString &cSC4Watercraft::GetDebugExtraText() const
{
	static cRZString text;
	cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(g_city_b43cec_00570AE0->GetWatercraftManager());
	int32_t mapX = -1, mapZ = -1;
	g_city_b43cec_00570AE0->PositionToCell(currentPosition.x, currentPosition.z, mapX, mapZ);
	text.Sprintf("Tow: %d, (FT,MT): (%d,%d), (Q,D): (%d,%d), Turn: %3.2f, Speed: %3.2f, Cell(%3d,%3d), Pos(%3.2f,%3.2f,%3.2f), Ornt<%3.2f,%3.2f,%3.2f>",
		towedBoat != 0, manager->ferryStationCount, manager->harborCount, isQueueing, isDocking, (double)steering, (double)speed, mapX, mapZ,
		(double)currentPosition.x, (double)currentPosition.y, (double)currentPosition.z, (double)currentDirection.x, (double)currentDirection.y, (double)currentDirection.z);
	return text;
}
#pragma code_seg()
