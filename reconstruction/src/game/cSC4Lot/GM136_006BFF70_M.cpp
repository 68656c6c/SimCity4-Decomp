#include "cSC4Lot.h"
#include "cISC4OccupantFilter.h"
#include "cISC4OccupantManager.h"
#include "SC4Point.h"

// takes the occupants that stand inside one lot; 0x38 bytes
class cSC4InsideLotOccupantFilter : public cISC4OccupantFilter
{
public:
	cSC4InsideLotOccupantFilter();   // 0x006BFB20
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *pOccupant);
	virtual bool IsOccupantTypeIncluded(uint32_t dwType);
	virtual bool IsPropertyHolderIncluded(cISCPropertyHolder *pProperties);
	void SetLot(const cISC4Lot *pLot);   // 0x006BFAC0

	char unknown_0x04[0x34];
};

extern cISC4OccupantManager *DAT_00b43d0c;

#pragma code_seg(".text$006BFF70")
void cSC4Lot::GetLotOccupants(std::list<cISC4Occupant *> &sOccupants) const
{
	SC4Point<int32_t> first;
	SC4Point<int32_t> last;
	first.x = mCells.left;
	first.y = mCells.top;
	last.x = mCells.right;
	last.y = mCells.bottom;
	cSC4InsideLotOccupantFilter *filter = new cSC4InsideLotOccupantFilter;
	filter->AddRef();
	filter->SetLot(this);
	DAT_00b43d0c->GetOccupantsByStandardCityCells(sOccupants, &first, &last, filter, -1);
	filter->Release();
}
#pragma code_seg()
