#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

void Bit1_RectSet(uint32_t *bits, int32_t width, const SC4Rect<int32_t> *cells);   // 0x00604180

#pragma code_seg(".text$006EAFD0")
void cSC4PowerSimulator::SetWireBits(const SC4Rect<int32_t> &cells)
{
	SC4Rect<int32_t> rect(cells.left, cells.top, cells.right, cells.bottom);
	Bit1_RectSet(wireBits, city->CellCountX(), &rect);
}
#pragma code_seg()
