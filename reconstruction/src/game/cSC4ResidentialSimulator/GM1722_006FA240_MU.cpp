#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FA240")
int32_t cSC4ResidentialSimulator::GetSchoolSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups)
{
	return GetSystemTotals(schools, data, true, requiredOccupantGroups);
}
#pragma code_seg()

#pragma code_seg(".text$006FA260")
int32_t cSC4ResidentialSimulator::GetHospitalSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups)
{
	return GetSystemTotals(hospitals, data, false, requiredOccupantGroups);
}
#pragma code_seg()
