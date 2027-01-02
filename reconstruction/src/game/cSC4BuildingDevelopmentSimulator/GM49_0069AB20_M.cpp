#include "cRZString.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern std::hash_map<uint32_t, cRZString> gExemplarNames;   // mExemplarNameMap

#pragma code_seg(".text$0069AB20")
cIGZString *cSC4BuildingDevelopmentSimulator::GetExemplarName(uint32_t exemplar) const
{
	return &gExemplarNames[exemplar];
}
#pragma code_seg()
