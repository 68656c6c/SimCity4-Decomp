#include "cISC4City.h"
#include "cSC4PathFinder.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$006D78B0")
bool cSC4PathFinder::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		cellCountX = DAT_00b43cec->CellCountX();
		cellCountZ = DAT_00b43cec->CellCountZ();
		distancesX.assign(cellCountX + 2, 0);
		distancesZ.assign(cellCountZ + 2, 0);
		distanceX = &distancesX[1];
		distanceZ = &distancesZ[1];
		return true;
	}
	return false;
}
#pragma code_seg()
