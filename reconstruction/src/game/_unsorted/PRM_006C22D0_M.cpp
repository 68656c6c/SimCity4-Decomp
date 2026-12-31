#include "cISC4TrafficSource.h"

// the traffic source part of cSC4Lot, at +0x1c of the lot
class cSC4Lot_006C22D0 : public cISC4TrafficSource
{
public:
	virtual SC4Rect<int32_t> GetSourceCells();

	SC4Rect<uint8_t> bounds;   // +0x20 of the lot
};

#pragma code_seg(".text$006C22D0")
SC4Rect<int32_t> cSC4Lot_006C22D0::GetSourceCells()
{
	return SC4Rect<int32_t>(bounds.left, bounds.top, bounds.right, bounds.bottom);
}
#pragma code_seg()
