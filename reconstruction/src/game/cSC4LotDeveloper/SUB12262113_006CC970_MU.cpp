#include <vector>
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4ZoneManager.h"
#include "cSC4LotDeveloper.h"
#include "SC4MessageIDs.h"

struct cRGBA_006CC970 { uint8_t red, green, blue, alpha; };

// one cell of the base texture of a lot
struct cBaseTextureCell_006CC970
{
	uint32_t texture;
	uint8_t x, z;
	uint8_t rotation;
	bool mirrored;
	cRGBA_006CC970 color;
	uint8_t field_0x0c[4];
};

class cISC4LotBaseTextureOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void SetCells(const cBaseTextureCell_006CC970 *cells, int count, int flag);
};

extern cISC4ZoneManager *DAT_00b43d14_006CC970;
extern cISC4City *DAT_00b43cec_006CC970;

// codegen-only as a helper: with the two comparisons written in place cl calls the element copy loop of push_back,
// the binary expands it
inline bool IsInsideCity_006CC970(const cSC4LotDeveloper *developer, int x, int z)
{
	return (uint32_t)x < (uint32_t)developer->mCellCountX && (uint32_t)z < (uint32_t)developer->mCellCountZ;
}

#pragma code_seg(".text$006CC970")
void cSC4LotDeveloper::SetEmptyLotBaseTexture(cISC4Lot *lot)
{
	int zoneType = lot->GetZoneType();
	switch (zoneType)
	{
	case 0:
	case 11:
	case 12:
	case 15:
		RemoveLotBaseTexture(lot);
		return;
	}
	cISC4ZoneManager *zoneManager = DAT_00b43d14_006CC970;
	uint32_t zoneColor = zoneManager->GetZoneDragColor(zoneType);
	cRGBA_006CC970 color;
	color.red = (uint8_t)(zoneColor >> 24);
	color.green = (uint8_t)(zoneColor >> 16);
	color.blue = (uint8_t)(zoneColor >> 8);
	color.alpha = zoneManager->GetZoneDisplayAlpha();
	SC4Rect<int32_t> cityBounds(0, 0, DAT_00b43cec_006CC970->CellCountX() - 1, DAT_00b43cec_006CC970->CellCountZ() - 1);
	SC4Rect<int32_t> bounds;
	lot->GetBoundingRect(bounds);
	bool drawEdges = true;
	if (zoneType >= 7 && zoneType <= 9)
	{
		uint8_t width;
		uint8_t depth;
		lot->GetSize(width, depth);
		if (width == 1 && depth == 1)
			drawEdges = false;
	}
	std::vector<cBaseTextureCell_006CC970> cells;
	for (int x = bounds.left; x <= bounds.right; ++x)
	{
		for (int z = bounds.top; z <= bounds.bottom; ++z)
		{
			if (IsInsideCity_006CC970(this, x, z))
			{
				int edges[4];
				edges[0] = 1;
				edges[1] = 1;
				edges[2] = 1;
				edges[3] = 1;
				if (drawEdges)
				{
					cISC4Lot *neighbour;
					--z;
					neighbour = 0;
					if (z >= cityBounds.top && z <= cityBounds.bottom)
						neighbour = mLotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[0] = 0;
					else if (lot->GetFacing() == 0)
						edges[0] = 2;
					z += 2;
					neighbour = 0;
					if (z >= cityBounds.top && z <= cityBounds.bottom)
						neighbour = mLotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[2] = 0;
					else if (lot->GetFacing() == 2)
						edges[2] = 2;
					--z;
					--x;
					neighbour = 0;
					if (x >= cityBounds.left && x <= cityBounds.right)
						neighbour = mLotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[3] = 0;
					else if (lot->GetFacing() == 3)
						edges[3] = 2;
					x += 2;
					neighbour = 0;
					if (x >= cityBounds.left && x <= cityBounds.right)
						neighbour = mLotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[1] = 0;
					else if (lot->GetFacing() == 1)
						edges[1] = 2;
					--x;
				}
				else
				{
					edges[0] = 0;
					edges[1] = 0;
					edges[2] = 0;
					edges[3] = 0;
				}
				cBaseTextureCell_006CC970 cell;
				cell.texture = 0;
				cell.rotation = 0;
				cell.mirrored = false;
				cell.field_0x0c[0] = 0xff;
				cell.field_0x0c[1] = 0xff;
				cell.color.alpha = 0xff;
				cell.color.blue = 0xff;
				cell.color.green = 0xff;
				cell.color.red = 0xff;
				cell.x = (uint8_t)x;
				cell.z = (uint8_t)z;
				uint8_t mirrored;
				GetBoundaryLotTexture(reinterpret_cast<cISC4LotDeveloper::BoundaryType *>(edges), cell.texture, cell.rotation, reinterpret_cast<bool &>(mirrored));
				cell.mirrored = mirrored != 0;
				cell.color = color;
				cell.field_0x0c[0] = 3;
				cells.push_back(cell);
			}
		}
	}
	cISC4LotBaseTextureOccupant *texture = 0;
	if (GetLotBaseTextureOccupant(lot, texture, true))
	{
		texture->SetCells(cells.begin(), cells.size(), 0);
		cISC4Occupant *occupant = texture->AsOccupant();
		if (occupant->IsFlagSet(1))
		{
			mOccupantManager->MoveOccupant(occupant, 0);
			occupant->PostOccupantMessage(kSC4MessageChangeOccupant, 0);
		}
		else
			mOccupantManager->InsertOccupant(occupant, 0);
		texture->Release();
	}
}
#pragma code_seg()
