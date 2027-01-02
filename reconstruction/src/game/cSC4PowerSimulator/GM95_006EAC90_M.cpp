#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EAC90")
void cSC4PowerSimulator::CellToPosition(int32_t cellX, int32_t cellZ, float &x, float &z)
{
	x = city->CellWidthX() * cellX;
	z = city->CellWidthZ() * cellZ;
}
#pragma code_seg()
