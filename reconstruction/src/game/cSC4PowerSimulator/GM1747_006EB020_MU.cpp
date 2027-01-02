#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

void Bit1_RectClear(uint32_t *bits, int32_t width, const SC4Rect<int32_t> *cells);   // 0x00604260

#pragma code_seg(".text$006EB020")
void cSC4PowerSimulator::ResetWireBits(const SC4Rect<int32_t> &cells)
{
	SC4Rect<int32_t> rect(cells.left, cells.top, cells.right, cells.bottom);
	Bit1_RectClear(wireBits, city->CellCountX(), &rect);
}
#pragma code_seg()
