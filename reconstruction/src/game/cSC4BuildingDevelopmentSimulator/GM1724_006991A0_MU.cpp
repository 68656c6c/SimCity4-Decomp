#include <map>
#include "cIGZDate.h"
#include "cISC4Simulator.h"
#include "cSCPropertyHelp.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct cSC4GrowthDeveloper_006991A0   // cSC4GrowthDeveloper, which has no complete header yet
{
	cSC4GrowthDeveloper_006991A0();   // 0x006B7310
	uint8_t pad_0x00[0x13c];
};
extern cISC4Simulator *gSimulator;   // 0x00B43D5C

#pragma code_seg(".text$006991A0")
void cSC4BuildingDevelopmentSimulator::CreateDeveloper(cISCPropertyHolder *holder)
{
	uint32_t type = 0;
	cSCPropertyHelp::GetPropertyValue(holder, 0x21, type);
	if (type != 0) {
		tDeveloperMap::iterator it = developers.find(type);
		if (it != developers.end()) {
			(*it).second->Init(holder);
		} else {
			cISC4GrowthDeveloper *developer = reinterpret_cast<cISC4GrowthDeveloper *>(new cSC4GrowthDeveloper_006991A0);
			developer->AddRef();
			developer->Init(holder);
			developers[type] = developer;
		}
		cISC4Simulator *simulator = gSimulator;
		lastBuildDays[type] = simulator->GetSimDate()->DayNumber();
	}
}
#pragma code_seg()
