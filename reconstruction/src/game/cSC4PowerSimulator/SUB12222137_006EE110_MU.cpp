#include <algorithm>
#include <list>
#include <new>
#include <stddef.h>
#include <vector>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4City.h"
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Occupant.h"
#include "cISC4PowerSimulator.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4PowerSimulator.h"
#include "SC4Rect.h"

typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborDeal> > > DealList;

void Bit1_Clear(uint32_t *bits, int pitch);   // 0x00603E00
int Bit1_SelectionGrow(uint32_t *bits, const uint32_t *source, int pitch, int maxSteps, int *minZ, int *maxZ);   // 0x00604570
bool Bit1_RectTestAny(const uint32_t *bits, int pitch, const SC4Rect<int32_t> *rect);   // 0x00604350
void Bit1_RectOr(uint32_t *bits, const uint32_t *source, int pitch, const SC4Rect<int32_t> *rect);   // 0x00604440

// Visits the cells of a rectangle in random order; layout from 0x0049C820, 0x0049CB10 and 0x0049D1C0.
class cRandomCellIterator_006EE110
{
public:
	cRandomCellIterator_006EE110(const SC4Rect<int32_t> &area, bool useStep)
		: mState_006EE110(1), mCellCount_006EE110(0), mIndex_006EE110(0), mCurrent_006EE110(0), mStep_006EE110(1)
	{
		mbUseStep = useStep;
		SetArea(area);
		Reset(true);
	}
	void SetArea(const SC4Rect<int32_t> &area)   // the inlined body of 0x0049C820
	{
		mRect = area;
		if (mRect.right < mRect.left)
			mRect.right = mRect.left;
		if (mRect.bottom < mRect.top)
			mRect.bottom = mRect.top;
		mbRectChanged = true;
	}
	void Reset(bool reshuffle);           // 0x0049D1C0

	// Body of 0x0049CB10 after its integrated source (not byte-verified here), as in 006F6A70.
	// codegen-only: noinline because the original calls it; the body must be visible, or tileX and tileZ get their
	// own slots (plain declaration tested in this source: 0.094).
	__declspec(noinline) bool GetNext(int *x, int *z)
	{
		if (mState_006EE110 == 2)
			return false;
		if (!mbUseStep)
		{
			int size = mCells.end() - mCells.begin();
			int i = mIndex_006EE110;
			if (i < size)
			{
				mIndex_006EE110 = i + 1;
				unsigned short cell = mCells[i];
				*x = (unsigned char)(cell >> 8);
				*z = (unsigned char)cell;
				if (mIndex_006EE110 == size)
					mState_006EE110 = 2;
				return true;
			}
		}
		else if (++mIndex_006EE110 <= mCellCount_006EE110)
		{
			mCurrent_006EE110 = (mStep_006EE110 + mCurrent_006EE110) % mCellCount_006EE110;
			*x = mCurrent_006EE110 % mRect.Width() + mRect.left;
			*z = mCurrent_006EE110 / mRect.Width() + mRect.top;
			if (mIndex_006EE110 == mCellCount_006EE110)
				mState_006EE110 = 2;
			return true;
		}
		mState_006EE110 = 2;
		return false;
	}

private:
	unsigned char mState_006EE110;           // 2 = finished
	bool mbUseStep;                 // too many cells for the list
	bool mbRectChanged;
	SC4Rect<int32_t> mRect;                // +0x04
	int mCellCount_006EE110;                 // +0x14
	std::vector<unsigned short> mCells;   // +0x18
	int mIndex_006EE110;                     // +0x24
	int mCurrent_006EE110;                   // +0x28
	int mStep_006EE110;                      // +0x2C
};

typedef std::list<cRZAutoRefCount<cISC4NeighborDeal> > StandardDealList;   // what cISC4NeighborsSimulator.h declares

#pragma code_seg(".text$006EE110")
void cSC4PowerSimulator::UpdatePowerGrid(uint32_t x, uint32_t z)
{
	Bit1_Clear(currentGridBits, city->CellCountX());
	currentGridBits[(city->CellCountX() / 32) * z + (x >> 5)] |= 1 << (x & 31);

	int minZ = z;
	int maxZ = z + 1;
	Bit1_SelectionGrow(currentGridBits, wireBits, city->CellCountX(), 600, &minZ, &maxZ);
	if (minZ > maxZ)
	{
		minZ = z;
		maxZ = z + 1;
	}
	if (maxZ >= city->CellCountZ())
		maxZ = city->CellCountZ() - 1;

	uint32_t produced = 0;
	for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(), end = powerPlants.end(); it != end; ++it)
	{
		if ((*it).state == 0)
		{
			cISC4Occupant *plant = (*it).plant;
			cS3DVector3 minimum, maximum;
			plant->GetBoundingBox(&minimum, &maximum);
			int left, top, right, bottom;
			PositionToCell(minimum.x, minimum.z, left, top);
			PositionToCell(maximum.x, maximum.z, right, bottom);
			SC4Rect<int32_t> rect(left, top, right, bottom);
			if (Bit1_RectTestAny(currentGridBits, city->CellCountX(), &rect))
			{
				produced += GetCurrentPowerProduced(plant);
				(*it).state = 1;
			}
		}
	}
	currentProduction += produced;

	int demand = 0;
	DealList consumers;
	neighborsSimulator->FindDeals(0x4773ffe0, reinterpret_cast<StandardDealList &>(consumers));
	DealList::iterator it;   // one variable for the three loops: they share the slot at +0x10
	for (it = consumers.begin(); it != consumers.end(); ++it)
	{
		cISC4NeighborDeal *deal = *it;
		cISC4RegionalCity *neighbor = deal->GetCityOnOtherSideOfConnection();
		if (deal->GetAmountUsed() < deal->GetAmount() && IsNeighborConnectedToCurrentGrid(neighbor, true, false))
			demand += deal->GetAmount() - deal->GetAmountUsed();
	}

	uint32_t supply = demand - (uint32_t)(produced * -1.1f);
	uint32_t available = (uint32_t)(supply / consumptionFactor.value);

	DealList importers;
	neighborsSimulator->FindDeals(0x4773ffe1, reinterpret_cast<StandardDealList &>(importers));
	for (it = importers.begin(); it != importers.end(); ++it)
	{
		cISC4NeighborDeal *deal = *it;
		cISC4RegionalCity *neighbor = deal->GetCityOnOtherSideOfConnection();
		if (deal->GetAmountUsed() < deal->GetAmount() && IsNeighborConnectedToCurrentGrid(neighbor, false, available > 0))
		{
			int amount = std::min<int>(available, deal->GetAmount() - deal->GetAmountUsed());
			if (amount > 0)
			{
				currentExport += amount;
				available -= amount;
				deal->SetAmountUsed(deal->GetAmountUsed() + amount);
			}
			else
				deal->SetFlags(0x20, true);
		}
	}

	// the grid is served in random order, in tiles_006EE110 of 8 x 8 cells
	SC4Rect<int32_t> tileArea;
	tileArea.left = 0;
	tileArea.right = (uint32_t)city->CellCountX() / 8 - 1;
	tileArea.top = (uint32_t)minZ / 8;
	tileArea.bottom = (uint32_t)maxZ / 8;
	cRandomCellIterator_006EE110 tiles_006EE110(tileArea, false);
	bool overloaded = false;
	int tileX, tileZ;
	while (tiles_006EE110.GetNext(&tileX, &tileZ))
	{
		SC4Rect<int32_t> tile(tileX * 8, tileZ * 8, tileX * 8 + 7, tileZ * 8 + 7);
		if (Bit1_RectTestAny(currentGridBits, city->CellCountX(), &tile))
		{
			uint32_t consumption = 0;
			int cellCount = 0;
			for (int cellX = tile.left; cellX <= tile.right; ++cellX)
			{
				for (int cellZ = tile.top; cellZ <= tile.bottom; ++cellZ)
				{
					if (IsCellInCurrentGrid(cellX, cellZ))
					{
						short cellConsumption = consumptionMap[cellX][cellZ];
						if (cellConsumption > 0)
						{
							consumption += cellConsumption;
							++cellCount;
						}
					}
				}
			}
			bool served = available > 0 && consumption <= available;
			currentDemand += consumption;
			if (served)
			{
				Bit1_RectOr(newPoweredBits, currentGridBits, city->CellCountX(), &tile);
				poweredConsumerCount += cellCount;
				available -= consumption;
			}
			else
				overloaded = true;
		}
	}
	if (overloaded)
		available = 0;

	uint32_t unused = (uint32_t)(available * consumptionFactor.value);
	currentConsumption += supply - unused;
	int used = supply - unused;

	neighborsSimulator->FindDeals(0x4773ffe0, reinterpret_cast<StandardDealList &>(consumers));
	for (it = consumers.begin(); it != consumers.end(); ++it)
	{
		cISC4NeighborDeal *deal = *it;
		cISC4RegionalCity *neighbor = deal->GetCityOnOtherSideOfConnection();
		if (deal->GetAmountUsed() < deal->GetAmount() && IsNeighborConnectedToCurrentGrid(neighbor, false, false))
		{
			int amount = std::min(used, deal->GetAmount() - deal->GetAmountUsed());
			currentImport += amount;
			used -= amount;
			deal->SetAmountUsed(deal->GetAmountUsed() + amount);
		}
	}
	MarkPowerPlantsAsVisited(used, std::max<int>(produced, used));
}
#pragma code_seg()
