#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

bool Bit1_PixelTest(const uint32_t *bits, int32_t width, int32_t x, int32_t z);   // 0x00603DD0

#pragma code_seg(".text$006EB070")
bool cSC4PowerSimulator::IsPowered(int32_t x, int32_t z) const
{
	return Bit1_PixelTest(poweredBits, city->CellCountX(), x, z);
}
#pragma code_seg()
