#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EACD0")
// The same code is in the slot of StandardCityCellToCell().
void cSC4PowerSimulator::CellToStandardCityCell(int32_t cellX, int32_t cellZ, int32_t &cityCellX, int32_t &cityCellZ) const
{
	cityCellX = cellX;
	cityCellZ = cellZ;
}
#pragma code_seg()
