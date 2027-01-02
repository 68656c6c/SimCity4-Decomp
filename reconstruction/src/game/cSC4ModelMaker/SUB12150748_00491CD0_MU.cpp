#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

class cHidesTriangles_00491CD0   // interface 0x4A10AFC2: cSC4UndergroundOccupant, class table 0x00AAAD40
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual void vfn_0xc4() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual void vfn_0xe0() = 0;
	virtual void vfn_0xe4() = 0;
	virtual void vfn_0xe8() = 0;
	virtual void vfn_0xec() = 0;
	virtual void vfn_0xf0() = 0;
	virtual void vfn_0xf4() = 0;
	virtual void vfn_0xf8() = 0;
	virtual void vfn_0xfc() = 0;
	virtual void vfn_0x100() = 0;
	virtual void vfn_0x104() = 0;
	virtual void vfn_0x108() = 0;
	virtual void vfn_0x10c() = 0;
	virtual void vfn_0x110() = 0;
	virtual void vfn_0x114() = 0;
	virtual void vfn_0x118() = 0;
	virtual void vfn_0x11c() = 0;
	virtual void vfn_0x120() = 0;
	virtual void vfn_0x124() = 0;
	virtual void vfn_0x128() = 0;
	virtual void vfn_0x12c() = 0;
	virtual void vfn_0x130() = 0;
	virtual void vfn_0x134() = 0;
	virtual void vfn_0x138() = 0;
	virtual void vfn_0x13c() = 0;
	virtual void vfn_0x140() = 0;
	virtual void vfn_0x144() = 0;
	virtual void vfn_0x148() = 0;
	virtual void vfn_0x14c() = 0;
	virtual void vfn_0x150() = 0;
	virtual void vfn_0x154() = 0;
	virtual void vfn_0x158() = 0;
	virtual void vfn_0x15c() = 0;
	virtual void vfn_0x160() = 0;
	virtual void vfn_0x164() = 0;
	virtual void vfn_0x168() = 0;
	virtual void vfn_0x16c() = 0;
	virtual void GetHiddenTriangles(bool *, bool *evenHidden, bool *oddHidden) = 0;   // +0x170, 0x0065A6F0
};

class cFoundation_00491CD0 : public cIGZUnknown   // interface 0xC8FCE101, which cSC4FoundationOccupant answers
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual int32_t GetKind() = 0;   // +0x24, our name
};

class cCoveredCells_00491CD0 : public cIGZUnknown   // interface 0x097F6D98 of a base texture
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual bool IsCellCovered(int32_t x, int32_t z, bool *covered) = 0;   // +0x1c, the name is a guess
};

__forceinline const int &Larger(const int &a, const int &b) { return a > b ? a : b; }
__forceinline const int &Smaller(const int &a, const int &b) { return a < b ? a : b; }

// Sets the flags of the terrain cells from the occupants on them: bits 0 and 1 hide the two triangles of a cell, bit 2 marks a cell that a base
// texture covers, bit 3 belongs to networks. With hide, all cells are hidden first. Returns whether a cell was changed by the second part.
#pragma code_seg(".text$00491CD0")
bool cSC4ModelMaker::DoTerrainHidingForCells(const SC4Rect<int32_t> &cells, bool hide)
{
	if (hide)
	{
		for (int x = cells.left; x <= cells.right; ++x)
		{
			for (int z = cells.top; z <= cells.bottom; ++z)
			{
				unsigned oldFlags = terrain->GetTerrainCellFlags(x, z);
				unsigned newFlags = (oldFlags & ~4u) | 3;
				if (newFlags != oldFlags)
					terrain->SetTerrainCellFlags(x, z, newFlags);
			}
		}
	}
	int width = cells.right - cells.left + 1;
	int depth = cells.bottom - cells.top + 1;
	std::vector<unsigned> flags(depth * width, 0);
	int i, j;
	for (i = 0; i < width; ++i)
	{
		for (j = 0; j < depth; j++)
			flags[i * depth + j] = terrain->GetTerrainCellFlags(cells.left + i, cells.top + j) & ~7u;
	}
	SC4Point<int32_t> last, first;
	first.x = cells.left;
	first.y = cells.top;
	last.x = cells.right;
	last.y = cells.bottom;
	SC4OccupantList occupants;
	occupantManager->GetOccupantsByStandardCityCells((std::list<cISC4Occupant *> &)occupants, &first, &last, viewFilter, -1);
	for (SC4OccupantList::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		unsigned occupantType = occupant->GetType();
		SC4Rect<int32_t> area;
		unsigned keep = 0xffffffff;
		unsigned set = 0;
		occupant->GetBoundingCityCells(area);
		int x = area.left;
		int z = area.top;
		if (occupantType == 0xc772bf98)
		{
			cISC4NetworkOccupant *network = 0;
			if (occupant->QueryInterface(0xa821ef94, (void **)&network) && network->HasNetworkFlag(0x4000) == 0)
			{
				keep = 0xfffffff7;
				if (network->HasNetworkFlag(0x1000000))
					set = 8;
				if (!network->HasNetworkFlag(0x8000000))
				{
					if (!network->HasNetworkFlag(0x2000000))
						set |= 1;
					if (!network->HasNetworkFlag(0x4000000))
						set |= 2;
				}
			}
			cHidesTriangles_00491CD0 *transition = 0;
			if (occupant->QueryInterface(0x4a10afc2, (void **)&transition))
			{
				bool unused = false, evenHidden = false, oddHidden = false;
				transition->GetHiddenTriangles(&unused, &evenHidden, &oddHidden);
				if (evenHidden)
					set |= 1;
				if (oddHidden)
					set |= 2;
			}
			if (transition != 0)
				transition->Release();
			if (network)
				network->Release();
		}
		else if (occupantType == 0x68fd0c69)
		{
			cFoundation_00491CD0 *foundation = 0;
			if (occupant->QueryInterface(0xc8fce101, (void **)&foundation) && foundation->GetKind() == 2)
			{
				cISC4Lot *lot = lotManager->GetLot(x, z, false);
				if (lot)
				{
					unsigned lotFlags = lot->GetFlags();
					if (lotFlags & 1)
					{
						if (lotFlags & 6)
							set = 3;
					}
				}
			}
			if (foundation)
				foundation->Release();
		}
		else if (occupantType == 0x497f6d9d)
		{
			cCoveredCells_00491CD0 *baseTexture = 0;
			if (occupant->QueryInterface(0x97f6d98, (void **)&baseTexture))
			{
				int firstX = Larger(area.left - cells.left, 0);
				int firstZ = Larger(area.top - cells.top, 0);
				int endX = Smaller(area.right - cells.left + 1, width);
				int endZ = Smaller(area.bottom - cells.top + 1, depth);
				for (int column = firstX; column < endX; ++column)
				{
					unsigned *columnFlags = &flags[column * depth];
					for (int row = firstZ; row < endZ; ++row)
					{
						bool covered = false;
						if (baseTexture->IsCellCovered(column, row, &covered) && covered)
							columnFlags[row] |= 4;
					}
				}
			}
			if (baseTexture)
				baseTexture->Release();
		}
		else if (occupantType == 0x2a183167 || occupantType == 0x8a13918a)
		{
			set = 3;
		}
		if (set || ~keep)
		{
			int firstX = Larger(area.left - cells.left, 0);
			int firstZ = Larger(area.top - cells.top, 0);
			int endX = Smaller(area.right - cells.left + 1, width);
			int endZ = Smaller(area.bottom - cells.top + 1, depth);
			for (int column = firstX; column < endX; ++column)
			{
				unsigned *columnFlags = &flags[column * depth];
				for (int row = firstZ; row < endZ; ++row)
					columnFlags[row] = (columnFlags[row] & keep) | set;
			}
		}
		occupant->Release();
	}
	hide = false;
	for (i = 0; i < width; ++i)
	{
		for (j = 0; j < depth; ++j)
		{
			unsigned oldFlags = terrain->GetTerrainCellFlags(cells.left + i, cells.top + j);
			unsigned newFlags = flags[i * depth + j];
			if (newFlags != oldFlags)
			{
				terrain->SetTerrainCellFlags(cells.left + i, cells.top + j, newFlags);
				hide = true;
			}
		}
	}
	return hide;
}
#pragma code_seg()
