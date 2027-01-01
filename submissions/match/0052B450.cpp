//@@block 0052B450
// Chooses the cells of a zone that the target covers: walks outwards from the position of the target and takes the first group
// of cells with an acceptable size.
#include <hash_set>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4CitySituationAdvice.h"
#include "cISC4TrafficNetworkMap.h"
#include "cISC4ZoneManager.h"
#include "cISC4Automaton.h"
#include "cISTETerrain.h"
#include "cRZRect.h"
#include "cS3DVector3.h"
#include "SC4Point.h"

inline bool operator==(const SC4Point<uint16_t> &a, const SC4Point<uint16_t> &b) { return a.x == b.x && a.y == b.y; }
struct tCellHash { size_t operator()(const SC4Point<uint16_t> &cell) const { return (static_cast<uint32_t>(cell.y) << 16) | cell.x; } };
// codegen-only: the allocator type only binds the bucket vector's functions to the game's own copies (0x0045D4F0, 0x004FBA20), as in 0x0069C370 and 0x00709BA0.
template <class T> struct tCellAllocator : std::allocator<T>
{
	template <class U> struct rebind { typedef tCellAllocator<U> other; };
	tCellAllocator() {}
	template <class U> tCellAllocator(const tCellAllocator<U> &) {}
};
typedef std::hash_set<SC4Point<uint16_t>, tCellHash, std::equal_to<SC4Point<uint16_t> >, tCellAllocator<SC4Point<uint16_t> > > tCellSet;

template <class T> class cISC4SimGrid : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual T GetValue(int32_t x, int32_t z) = 0;   // +0x1c
};

// Walks over the cells around a start cell in growing rings.
class SpiralIterator
{
public:
	SpiralIterator(int startX = 0, int startZ = 0) : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise(true), steps(0)
	{
		Reset(startX, startZ);
	}
	void SetBounds(const cRZRect &bounds)
	{
		range = bounds;
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int startX, int startZ);    // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850

private:
	void SetNextEndpoint();                // 0x0043FE80
	bool Turn();                           // 0x00440420

	int x, z;
	int ringX, ringZ;               // where the walk turns next
	cRZRect range;                  // +0x10
	unsigned char clockwise;        // +0x20
	int direction;                  // +0x24
	unsigned char state;            // +0x28: 0 at the start, 1 walking, 2 done
	bool alongX;                    // +0x29
	unsigned char finished;         // +0x2a: one bit per side that left the range
	int steps;                      // +0x2c
};

// The methods are inline, as in a header: with all four bodies known cl keeps the start cell of InitZoneCoverageCells in registers although its address
// went to GetNext, and it compiles the four functions themselves to the bytes at their addresses.
inline void SpiralIterator::Reset(int startX, int startZ)
{
	x = startX;
	z = startZ;
	steps = 0;
	if (clockwise == 1)
	{
		ringX = startX + 1;
		ringZ = startZ;
		alongX = true;
		direction = 1;
	}
	else
	{
		ringX = startX - 1;
		ringZ = startZ;
		alongX = true;
		direction = -1;
	}
	finished = 0;
	state = 0;
	if (!range.ContainsInclusive(startX, startZ))
	{
		state = 2;
		finished = 0xf;
	}
}

inline void SpiralIterator::SetNextEndpoint()
{
	if (alongX)
	{
		if ((clockwise == 0 && direction < 0) || (clockwise == 1 && direction > 0))
			steps++;
		alongX = false;
		ringX = x;
		if (clockwise == 0)
			direction = -direction;
		ringZ = direction + z;
	}
	else
	{
		alongX = true;
		if (clockwise == 1)
			direction = -direction;
		if (direction > 0)
			direction++;
		else
			direction--;
		ringX = x + direction;
		ringZ = z;
	}
}

inline bool SpiralIterator::Turn()
{
	if (finished == 0xf)
		return false;
	if (alongX)
	{
		if (direction > 0)
		{
			if (x > range.right)
			{
				finished |= 1;
				SetNextEndpoint();
				x = ringX;
				z = ringZ;
				return Turn();
			}
			SetNextEndpoint();
			if (z < range.top)
				z = range.top;
		}
		else
		{
			if (x < range.left)
			{
				finished |= 2;
				SetNextEndpoint();
				x = ringX;
				z = ringZ;
				return Turn();
			}
			SetNextEndpoint();
			if (z > range.bottom)
				z = range.bottom;
		}
	}
	else
	{
		if (direction > 0)
		{
			if (z > range.bottom)
			{
				finished |= 4;
				SetNextEndpoint();
				x = ringX;
				z = ringZ;
				return Turn();
			}
			SetNextEndpoint();
			if (x > range.right)
				x = range.right;
		}
		else
		{
			if (z < range.top)
			{
				finished |= 8;
				SetNextEndpoint();
				x = ringX;
				z = ringZ;
				return Turn();
			}
			SetNextEndpoint();
			if (x < range.left)
				x = range.left;
		}
	}
	return true;
}

inline bool SpiralIterator::GetNext(int &cellX, int &cellZ)
{
	if (state == 2)
		return false;
	if (state == 0)
	{
		state = 1;
	}
	else
	{
		if (alongX)
		{
			if (direction > 0)
			{
				if (++x > range.right)
					x = ringX;
				if (x == ringX)
					Turn();
			}
			else
			{
				if (--x < range.left)
					x = ringX;
				if (x == ringX)
					Turn();
			}
		}
		else
		{
			if (direction > 0)
			{
				if (++z > range.bottom)
					z = ringZ;
				if (z == ringZ)
					Turn();
			}
			else
			{
				if (--z < range.top)
					z = ringZ;
				if (z == ringZ)
					Turn();
			}
		}
	}
	if (finished == 0xf)
	{
		state = 2;
		return false;
	}
	cellX = x;
	cellZ = z;
	return true;
}

class cSC4CitySituationManager
{
public:
	void InitZoneCoverageCells();
	void FloodFillWaterZone(int x, int z, int zone, tCellSet &cells, unsigned int &count, unsigned int limit, int width, int height,
		cISC4SimGrid<int8_t> *grid);   // 0x00527EA0

	char pad_0x000[0x9f4];
	cRZAutoRefCount<cISC4CitySituationAdvice> situation;   // +0x9f4
	char pad_0x9f8[0xa4c - 0x9f8];
	cRZAutoRefCount<cISC4Automaton> automaton;             // +0xa4c
	char pad_0xa50[0xaa8 - 0xa50];
	tCellSet coverageCells;                                // +0xaa8
};

extern cISC4City *gCity;                       // 0x00B43CEC
extern cISTETerrain *gTerrain;                 // 0x00B43CF4
extern cISC4ZoneManager *gZoneManager;         // 0x00B43D14
extern cISC4TrafficNetworkMap *gNetworkMap;    // 0x00B43D54
extern float gVectorInit;                      // 0x00B227E0

inline void Clamp(int &value, int minimum, int maximum)
{
	if (value < minimum)
		value = minimum;
	else if (value > maximum)
		value = maximum;
}

#pragma code_seg(".text$0052B450")
void cSC4CitySituationManager::InitZoneCoverageCells()
{
	cISC4SimGrid<int8_t> *grid = gZoneManager->GetZoneGrid();
	cISC4TrafficNetworkMap *networkMap = gNetworkMap;
	cISC4City *city = gCity;
	int cellCountX = city->CellCountX();
	int cellCountZ = city->CellCountZ();
	float innerRadius = situation->GetMinTargetDistance();
	float outerRadius = situation->GetMaxTargetDistance();
	if (outerRadius < 1.0f)
		outerRadius = city->CellWidthX() * cellCountX;

	int coverageType = situation->GetCoverageType();
	int zone;
	if (coverageType == 1)
		zone = situation->GetCoverageZone();
	else
		zone = 0;
	bool water = coverageType == 6;
	bool withoutNetwork = coverageType == 5;

	uint32_t minCount = situation->GetCoverageCellsMin();
	uint32_t maxCount = situation->GetCoverageCellsMax();
	uint32_t cityCells = cellCountZ * cellCountX;
	// codegen-only: two tests with an assignment each; cl merges them into one, only the order of the stack slots shows the second assignment
	if (maxCount == 0)
		maxCount = cityCells;
	else if (maxCount > cityCells)
		maxCount = cityCells;
	if (minCount > maxCount)
		minCount = maxCount;

	cS3DVector3 position(gVectorInit);
	automaton->GetPosition(position);
	int startX, startZ;
	city->PositionToCell(position.x, position.z, startX, startZ);
	int outerLeft, outerTop, outerRight, outerBottom;
	city->PositionToCell(position.x - outerRadius, position.z - outerRadius, outerLeft, outerTop);
	city->PositionToCell(position.x + outerRadius, position.z + outerRadius, outerRight, outerBottom);
	int innerLeft, innerTop, innerRight, innerBottom;
	city->PositionToCell(position.x - innerRadius, position.z - innerRadius, innerLeft, innerTop);
	city->PositionToCell(position.x + innerRadius, position.z + innerRadius, innerRight, innerBottom);
	Clamp(outerLeft, 0, cellCountX - 1);
	Clamp(outerTop, 0, cellCountZ - 1);
	Clamp(outerRight, 0, cellCountX - 1);
	Clamp(outerBottom, 0, cellCountZ - 1);
	Clamp(innerLeft, 0, cellCountX - 1);
	Clamp(innerTop, 0, cellCountZ - 1);
	Clamp(innerRight, 0, cellCountX - 1);
	Clamp(innerBottom, 0, cellCountZ - 1);

	SpiralIterator starts;
	starts.SetBounds(cRZRect(outerLeft, outerTop, outerRight, outerBottom));
	starts.Reset(startX, startZ);
	int startCellX, startCellZ;
	while (starts.GetNext(startCellX, startCellZ))
	{
		if (startCellX >= innerLeft && startCellX <= innerRight && startCellZ >= innerTop && startCellZ <= innerBottom)
			continue;
		if (grid->GetValue(startCellX, startCellZ) != zone)
			continue;

		tCellSet found;
		uint32_t count = 0;
		if (water)
			FloodFillWaterZone(startCellX, startCellZ, zone, found, count, maxCount, cellCountX, cellCountZ, grid);
		else
		{
			SpiralIterator around(startCellX, startCellZ);
			cRZRect bounds(0, 0, cellCountX - 1, cellCountZ - 1);
			around.SetBounds(bounds);
			int cellX, cellZ;
			while (around.GetNext(cellX, cellZ))
			{
				if (count >= maxCount)
					break;
				if (grid->GetValue(cellX, cellZ) == zone && !gTerrain->CellHasWater(cellX, cellZ)
					&& (!withoutNetwork || !networkMap->SafeGetTileInfoAtCell(cellX, cellZ)))
				{
					found.insert(SC4Point<uint16_t>(cellX, cellZ));
					count++;
				}
				else
				{
					// the group ends here in this direction
					if (cellX > startCellX)
						bounds.right = cellX;
					else if (cellX < startCellX)
						bounds.left = cellX;
					if (cellZ > startCellZ)
						bounds.bottom = cellZ;
					else if (cellZ < startCellZ)
						bounds.top = cellZ;
					around.SetBounds(bounds);
				}
			}
		}
		if (count >= minCount && count <= maxCount)
		{
			coverageCells = found;
			return;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the recorded draft's bucket-count search halves the remaining length before using it to advance the pointer, so it can pick a wrong prime; the original advances by the old half + 1
// improves: 0052B450
// needs-merge-with: src/game/SpiralIterator/GM230_00440850_M.cpp
// needs-merge-with: src/game/SpiralIterator/GM230_00440850_M.cpp src/game/SpiralIterator/SUB12270351_0043FE10_MU.cpp
// submitted: ploppable-llama; model claude-opus-5-6
// improves: 0052B450
