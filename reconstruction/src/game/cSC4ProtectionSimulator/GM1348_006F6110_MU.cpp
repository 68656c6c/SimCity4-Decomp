#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F6110")
void cSC4ProtectionSimulator::UpdateBothGridsByPosition(float x, float z, float radius)
{
	int32_t tractX, tractZ;
	protectionGrid->PositionToTract(x, z, tractX, tractZ);
	int32_t tractRadius = (int32_t)(protectionGrid->GetOneOverTractWidthX() * radius);
	UpdateUnadjustedProtectionGrid();
	CalculateAndWriteAdjustedGridDataByCell(tractX, tractZ, tractRadius, unadjustedGrid->GetGridData(), protectionGrid->GetGridData());
}
#pragma code_seg()
