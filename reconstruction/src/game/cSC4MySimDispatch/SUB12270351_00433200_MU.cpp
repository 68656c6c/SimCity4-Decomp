#include <deque>
#include "cISC4TrafficNetworkMap.h"

// one step of the commute; type 0xfe marks a change of vehicle
struct SwitchPathSegment_00433200
{
	unsigned char cellX, cellZ;
	unsigned char travelType;
};
extern cISC4TrafficNetworkMap *DAT_00b43d54_00433200;
class cSC4MySimDispatch_00433200
{
public:
	bool StartPathLeg();      // 0x00433200

	char pad_0x00[0x2c];
	int legEnd;               // 0x2c, first segment behind the current leg
	int legStart;             // 0x30
	char pad_0x34[0x128 - 0x34];
	std::deque<SwitchPathSegment_00433200> path;   // 0x128
};
// (class from 00434230; the interface name and slot names are inferred)
#pragma code_seg(".text$00433200")
bool cSC4MySimDispatch_00433200::StartPathLeg()
{
	cISC4TrafficNetworkMap *net = DAT_00b43d54_00433200;
	bool found = false;
	for (; legStart < legEnd; legStart++)
	{
		if (net->FindNetworkOccupant(path[legStart].cellX, path[legStart].cellZ, 0x1fcf, false))
		{
			found = true;
			break;
		}
	}
	return found;
}
#pragma code_seg()
#pragma code_seg()
// @place 00431AF0 ?_M_advance@?$_Deque_iterator_base@USwitchPathSegment_00433200@@@_STL@@QAEXH@Z
