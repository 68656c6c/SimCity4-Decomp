#include <map>
#include <set>
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::map<uint32_t, std::set<std::pair<int, int> > > GrowthMarkMap_0069B070;
extern GrowthMarkMap_0069B070 DAT_00b485e0_0069B0B0;   // mGrowthMarks: the tracts already tried, by developer type
extern uint32_t DAT_00b48544;                 // type of the developer whose tracts are looked at, 0x0069B0B0

#pragma code_seg(".text$0069B070")
bool cSC4BuildingDevelopmentSimulator::IsTractUnmarked(const cISC4GrowthDeveloper::GrowthItem &item)
{
	std::set<std::pair<int, int> > &marks = DAT_00b485e0_0069B0B0[DAT_00b48544];
	return marks.find(std::pair<int, int>(item.tractX, item.tractZ)) == marks.end();
}
#pragma code_seg()
