#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EAC40")
void cSC4PowerSimulator::PositionToCell(float x, float z, int32_t &cellX, int32_t &cellZ)
{
	cellX = (int32_t)(x * (1.0f / city->CellWidthX()));
	cellZ = (int32_t)(z * (1.0f / city->CellWidthZ()));
}
#pragma code_seg()
