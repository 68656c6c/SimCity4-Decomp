#include "cISTETerrain.h"
#include "cSC4ModelMaker.h"

// interface ID 0xC8FCE101, which cSC4FoundationOccupant answers
class cISC4FoundationOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0;
	virtual int32_t GetKind() = 0;   // +0x24, our name
};

#pragma code_seg(".text$00492440")
bool cSC4ModelMaker::DoTerrainHidingForOccupantCells(cISC4Occupant *occupant, uint32_t occupantType, bool hide)
{
	bool result = false;
	SC4Rect<int32_t> cells;
	occupant->GetBoundingCityCells(cells);
	if (cells.left <= cells.right && cells.top <= cells.bottom && cells.Intersect(cells, cityCells))
	{
		bool hideNow = false;
		cISC4FoundationOccupant *foundation;
		if (occupantType == 0x68fd0c69 && hide && occupant->QueryInterface(0xc8fce101, (void **)&foundation))
		{
			hideNow = foundation->GetKind() == 2;
			foundation->Release();
		}
		if (!DoTerrainHidingForCells(cells, hideNow))
			return false;
		cells.right++;
		cells.bottom++;
		result = true;
		terrain->RedisplayTerrain(false, false, cells, 0);
	}
	return result;
}
#pragma code_seg()
