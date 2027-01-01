// Makes the one-way directions along a dragged network agree: first follows the pieces from both ends, then drops contradictions between the sides of a cell.
#include <vector>
#include <hash_set>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

template <class T> struct cGameAllocator_0063A640_0063A640 : std::allocator<T>
{
	template <class U> struct rebind { typedef cGameAllocator_0063A640_0063A640<U> other; };
	cGameAllocator_0063A640_0063A640() {}
	template <class U> cGameAllocator_0063A640_0063A640(const cGameAllocator_0063A640_0063A640<U> &) {}
};
// the game's own copies of the hash table's copy and the bucket vector's reserve and _M_fill_insert (0x0050DA70, 0x0045D4F0, 0x004FBA20)
// are bound to this allocator, as in the integrated 0x00709BA0; the name is ours
typedef std::hash_set<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long>, cGameAllocator_0063A640_0063A640<unsigned long> > tCellSet_0063A640;

struct cPoint_0063A640 { int x, z; };
// a cell and the side it was reached from (-1: none)
struct tCellSide_0063A640
{
	int x, z, side;
	tCellSide_0063A640(const cPoint_0063A640 &cell, int cellSide) : x(cell.x), z(cell.z), side(cellSide) {}
};
// the cells of one row: indices into the cell list
struct cSegment_0063A640 { uint32_t first, last; int field_0x08; };

#define SLOTS4_0063A640(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16_0063A640(a) SLOTS4_0063A640(a##0) SLOTS4_0063A640(a##1) SLOTS4_0063A640(a##2) SLOTS4_0063A640(a##3)
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	SLOTS4_0063A640(vfn_a) virtual void vfn_0x1C();
	virtual bool HasNetworkFlag(uint32_t flag);   // +0x20
	SLOTS16_0063A640(vfn_b) SLOTS16_0063A640(vfn_c) SLOTS16_0063A640(vfn_d) virtual void vfn_0xE4_0063A640(); virtual void vfn_0xE8_0063A640();
	virtual void GetOccupiedCell(uint32_t &x, uint32_t &z);   // +0xec
};
class cSC4NetworkTunnelOccupant_0063A640 : public cIGZUnknown
{
public:
	cISC4NetworkOccupant *GetOtherEndOccupant();   // 0x00647570, returns the member at +0x1d0
};

struct tOneWayDirections_0063A640
{
	uint8_t bits;
	uint8_t Get(int side) const { return (bits >> (side * 2)) & 3; }
	// the side is a byte here (0x0063A943) and an int in Get() and Set()
	bool HasDirection(uint8_t side) const { return ((bits >> (side * 2)) & 3) != 0; }
	// codegen-only: side * 2 is written out twice; with a named shift, as in the matched 0x0062A5C0, two instructions of the second phase
	// (0x0063AD7C, side - 2) come out in another order. Which of the two spellings the original had is inferred.
	void Set(int side, uint8_t value) { bits = (bits & ~(3 << (side * 2))) + (value << (side * 2)); }
};
struct tEdgeFlags_0063A640
{
	uint32_t flags;
	int CountSides() const { return ((((flags & 0x7070707) + 0x7070707) & 0x8080808) * 0x1010101) >> 27; }
};
struct tCellInfo_0063A640
{
	cPoint_0063A640 position;
	uint32_t networkFlags;      // +0x08
	cISC4NetworkOccupant *occupant;    // +0x0c
	bool visited;               // +0x10
	char pad_0x11[7];
	tEdgeFlags_0063A640 edgeFlags[13];     // +0x18
	int field_0x4c;
	tOneWayDirections_0063A640 oneWaySides;      // +0x50
	char pad_0x51;
	bool field_0x52;
	char pad_0x53[4];
	bool changed;               // +0x57
};
class cSC4NetworkWorldCache_0063A640
{
public:
	tCellInfo_0063A640 *GetCell(uint32_t cellKey);   // 0x00647A20
	char pad_0x00[0x38];
};
extern const int kSideX_00AA8B74_0063A640[4];   // -1, 0, 1, 0
extern const int kSideZ_00AA8B84_0063A640[4];

class cSC4NetworkTool_0063A640
{
public:
	tCellInfo_0063A640 *GetCellInfo_0063A640(uint32_t cellKey);   // 0x00633220
	void ResolveOneWayConflicts(int networkType);
	bool IsInside_0063A640(uint32_t x, uint32_t z) const { return x < mCityWidth && z < mCityHeight; }

	char pad_0x000[0x1c];
	cSC4NetworkWorldCache_0063A640 mWorldCache;           // +0x01c
	std::vector<cSegment_0063A640> mSegments;             // +0x054
	std::vector<cPoint_0063A640> mCells;                  // +0x060
	char pad_0x06c[4];
	int mRowCount;                               // +0x070
	char pad_0x074[0x10];
	tCellSet_0063A640 mChangedCells;  // +0x084
	char pad_0x098[0x240 - 0x98];
	uint32_t mCityWidth;                         // +0x240
	uint32_t mCityHeight;                        // +0x244
};

#pragma code_seg(".text$0063A640")
void cSC4NetworkTool_0063A640::ResolveOneWayConflicts(int networkType)
{
	std::vector<tCellSide_0063A640> current;
	std::vector<tCellSide_0063A640> next;
	// the first and the last row
	for (int row = 0;; row = mRowCount - 1)
	{
		for (uint32_t i = mSegments[row].first; i <= mSegments[row].last; ++i)
			current.push_back(tCellSide_0063A640(mCells[i], -1));
		if (row == mRowCount - 1)
			break;
	}

	while (!current.empty())
	{
		for (std::vector<tCellSide_0063A640>::iterator it = current.begin(); it != current.end(); ++it)
		{
			tCellInfo_0063A640 *cell = mWorldCache.GetCell((it->z << 16) + it->x);
			cell->visited = true;
			if (!cell->changed)
			{
				cell->changed = true;
				mChangedCells.insert((it->z << 16) + it->x);
			}
			int sideCount = cell->edgeFlags[networkType].CountSides();
			if (sideCount < 1 || sideCount > 2)
				continue;

			// a tunnel continues at its other end
			int jumpSide = -1;
			int jumpX, jumpZ;
			if (cell->occupant && cell->occupant->HasNetworkFlag(0x80000))
			{
				cSC4NetworkTunnelOccupant_0063A640 *tunnel = 0;
				if (cell->occupant->QueryInterface(0x8a4bd52b, (void **)&tunnel))
				{
					uint32_t x, z;
					tunnel->GetOtherEndOccupant()->GetOccupiedCell(x, z);
					jumpX = x;
					jumpZ = z;
					if (jumpX < it->x)
						jumpSide = 0;
					else if (jumpZ < it->z)
						jumpSide = 1;
					else if (jumpX > it->x)
						jumpSide = 2;
					else if (jumpZ > it->z)
						jumpSide = 3;
				}
				if (tunnel)
					tunnel->Release();
			}

			int from = it->side;
			int to = -1;
			tCellInfo_0063A640 *target = 0;
			for (int side = 0; side < 4; ++side)
			{
				if (cell->oneWaySides.HasDirection(side))
				{
					int x = kSideX_00AA8B74_0063A640[side] + it->x;
					int z = kSideZ_00AA8B84_0063A640[side] + it->z;
					if (side == jumpSide)
					{
						x = jumpX;
						z = jumpZ;
					}
					if (IsInside_0063A640(x, z))
					{
						tCellInfo_0063A640 *neighbour = GetCellInfo_0063A640((z << 16) + x);
						if (neighbour && !neighbour->field_0x52)
						{
							if (neighbour->visited && (from < 0 || side == from))
								from = side;
							else
							{
								to = side;
								target = neighbour;
							}
						}
					}
				}
			}

			if (from >= 0 && to >= 0)
			{
				uint8_t fromDirection = cell->oneWaySides.Get(from);
				uint8_t oldDirection = cell->oneWaySides.Get(to);
				uint8_t direction = to == (from ^ 1) ? fromDirection ^ 3 : fromDirection;
				if (oldDirection != direction)
				{
					cell->oneWaySides.Set(to, direction);
					if (target)
					{
						tCellSide_0063A640 reached(target->position, (to - 2) & 3);
						target->oneWaySides.Set((to - 2) & 3, direction);
						next.push_back(reached);
					}
				}
			}
		}
		current.swap(next);
		next.clear();
	}

	tCellSet_0063A640 pending(mChangedCells);
	tCellSet_0063A640 found;
	while (!pending.empty())
	{
		for (tCellSet_0063A640::iterator it = pending.begin(); it != pending.end(); ++it)
		{
			const unsigned long &key = *it;
			tCellInfo_0063A640 *cell = GetCellInfo_0063A640(key);
			const tEdgeFlags_0063A640 &edges = cell->edgeFlags[networkType];
			int directions[4] = { 0 };
			for (int i = 0; i < 4; ++i)
			{
				int side = ((edges.flags >> (i * 8)) + i) & 3;
				int direction = cell->oneWaySides.Get(i);
				if (direction)
				{
					int &previous = directions[side];
					if (!((side ^ i) & 2))
						direction ^= 3;
					if (previous && previous != direction)
					{
						cell->oneWaySides.Set(side, 0);
						uint32_t x = (key & 0xffff) + kSideX_00AA8B74_0063A640[side];
						uint32_t z = (key >> 16) + kSideZ_00AA8B84_0063A640[side];
						if (IsInside_0063A640(x, z))
						{
							tCellInfo_0063A640 *neighbour = GetCellInfo_0063A640((z << 16) + x);
							if (neighbour)
							{
								neighbour->oneWaySides.Set((side - 2) & 3, 0);
								if (!neighbour->changed)
								{
									neighbour->changed = true;
									found.insert(key);   // the key of this cell, not of the changed neighbour
								}
							}
						}
					}
					previous = direction;
				}
			}
		}
		mChangedCells.insert(found.begin(), found.end());
		pending.swap(found);
		found.clear();
	}
}
#pragma code_seg()
