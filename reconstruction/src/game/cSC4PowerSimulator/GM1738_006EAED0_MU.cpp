#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

void Bit1_Clear(uint32_t *bits, int32_t width);   // 0x00603E00

inline int32_t GetCellCount(cISC4City *const &city)
{
	return city->CellCountX() * city->CellCountZ();
}

#pragma code_seg(".text$006EAED0")
void cSC4PowerSimulator::InitMarkAndWireBits()
{
	int32_t count = GetCellCount(city) / 32;
	bitWordCount = count;
	currentGridBits = new uint32_t[count];
	Bit1_Clear(currentGridBits, city->CellCountX());
	wireBits = new uint32_t[bitWordCount];
	Bit1_Clear(wireBits, city->CellCountX());
	poweredBits = new uint32_t[bitWordCount];
	Bit1_Clear(poweredBits, city->CellCountX());
	newPoweredBits = new uint32_t[bitWordCount];
	Bit1_Clear(newPoweredBits, city->CellCountX());
}
#pragma code_seg()
