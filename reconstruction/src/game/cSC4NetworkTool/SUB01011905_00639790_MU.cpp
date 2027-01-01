#include <vector>
#include <stdlib.h>
#include "cRZAutoRefCount.h"
#pragma intrinsic(abs)

struct cPoint_00639790
{
	int x, z;
};
// lowest and highest cell of one row
struct cSpan_00639790 { int low, high; };
// codegen-only: the span is passed by value; known only from the bytes
inline bool IsSingleCell_00639790(cSpan_00639790 span) { return span.low == span.high; }
inline void Widen_00639790(cSpan_00639790 &span, int by)
{
	if (by < 0)
		span.low += by;
	else
		span.high += by;
}
// an empty row: the first cell narrows it
// codegen-only: that this is a helper; known only from the bytes
inline void StartRow_00639790(cSpan_00639790 &span) { span.low = 100000; span.high = -100000; }
// the cells of one row: indices into the cell list
struct cSegment_00639790
{
	unsigned int first, last;
	int field_0x08;
};

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned int iid, void **object);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};
#define SLOTS4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16_00639790(a) SLOTS4(a##0) SLOTS4(a##1) SLOTS4(a##2) SLOTS4(a##3)
class cISC4Occupant : public cIGZUnknown {};
class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	SLOTS16_00639790(vfn_a) SLOTS16_00639790(vfn_b) virtual void vfn_0x8C_00639790(); virtual void vfn_0x90_00639790(); virtual void vfn_0x94_00639790();
	virtual unsigned int GetEdgeTypesFlag(int networkType);   // +0x98
};
class cISC4OccupantFilter : public cIGZUnknown {};
class cISC4OccupantManager
{
public:
	SLOTS16_00639790(vfn_a) SLOTS16_00639790(vfn_b)
	virtual bool GetFirstOccupantByStandardCityCell(void **occupant, int x, int z, cISC4OccupantFilter *filter);   // +0x80
};

class cIOccupantFilterBase_00639790 { public: virtual void vfn_b_0x00(); };
class cSC4OccupantFilter : public cISC4OccupantFilter, public cIOccupantFilterBase_00639790
{
public:
	cSC4OccupantFilter();   // 0x005EA080
	int mRefCount;          // +0x08
};
// vtables 0x00AA8BBC, 0x00AA8BA4
class cNetworkToolFilter_00639790 : public cSC4OccupantFilter
{
public:
	cNetworkToolFilter_00639790(cIGZUnknown *owner) : mOwner_00639790(owner) {}
	virtual bool QueryInterface(unsigned int iid, void **object);
	virtual void vfn_b_0x00();
	cRZAutoRefCount<cIGZUnknown> mOwner_00639790;   // +0x0c
};

struct tNetworkTypeInfo_00639790
{
	char pad_0x00[0x1c];
	unsigned int width;    // +0x1c
	unsigned int length;   // +0x20
	char pad_0x24[0xf0];
};
extern tNetworkTypeInfo_00639790 gNetworkTypeInfo_00B452C8_00639790[];
extern bool gRowsAlongX_00B464F0_00639790;

class cSC4NetworkTool_00639790
{
public:
	SLOTS16_00639790(vfn_a) SLOTS16_00639790(vfn_b) SLOTS16_00639790(vfn_c) SLOTS16_00639790(vfn_d)
	virtual bool vfn_0x100_00639790();
	virtual bool vfn_0x104_00639790(int x, int z);
	// one of sideX and sideZ is 1: the axis along which the cells of one row lie
	void BuildRows(cPoint_00639790 &start, cPoint_00639790 &end, int sideX, int sideZ, int networkType);

	char pad_0x004[0x44];
	cISC4OccupantManager *mOccupantManager;   // +0x048
	char pad_0x04c[8];
	std::vector<cSegment_00639790> mSegments;   // +0x054
	std::vector<cPoint_00639790> mCells;        // +0x060
	char pad_0x06c[4];
	int mRowCount;                     // +0x070, length of the line
	int mShortLength;                  // +0x074
	char pad_0x078[8];
	int mMinorDirection;               // +0x080
	char pad_0x084[0x240 - 0x84];
	unsigned int mCityWidth;           // +0x240
	unsigned int mCityHeight;          // +0x244
	char pad_0x248[0x364 - 0x248];
	cIGZUnknown *mFilterOwner;         // +0x364
};

#pragma code_seg(".text$00639790")
void cSC4NetworkTool_00639790::BuildRows(cPoint_00639790 &start, cPoint_00639790 &end, int sideX, int sideZ, int networkType)
{
	const tNetworkTypeInfo_00639790 &type = gNetworkTypeInfo_00B452C8_00639790[networkType];
	int x = start.x;
	int z = start.z;
	int row = 0;
	std::vector<cSpan_00639790> spans;
	spans.resize(mRowCount + 1);
	gRowsAlongX_00B464F0_00639790 = sideX != 0;
	bool lastStepWasX = true;
	StartRow_00639790(spans[row]);
	for (;;)
	{
		cSpan_00639790 &span = spans[row];
		if (gRowsAlongX_00B464F0_00639790)
		{
			if (x < span.low)
				span.low = x;
			if (x > span.high)
				span.high = x;
		}
		else
		{
			if (z < span.low)
				span.low = z;
			if (z > span.high)
				span.high = z;
		}
		if ((x == end.x && z == end.z) || row == mRowCount)
			break;
		int dx = end.x - x;
		int dz = end.z - z;
		unsigned int distanceX = abs(dx);
		unsigned int distanceZ = abs(dz);
		if (distanceX > distanceZ)
		{
			if (dx > 0)
				x++;
			else
				x--;
			lastStepWasX = true;
		}
		else if (distanceX < distanceZ)
		{
			if (dz > 0)
				z++;
			else
				z--;
			lastStepWasX = false;
		}
		else if (lastStepWasX)
		{
			if (dz > 0)
				// codegen-only: equal arms, inferred from the registers of the span list and of mSegments
				if (dx < 0)
				{
					z++;
				}
				else
				{
					z++;
				}
			else
				z--;
			lastStepWasX = false;
		}
		else
		{
			if (dx > 0)
				x++;
			else
				x--;
			lastStepWasX = true;
		}
		// codegen-only: the two sides are tested apart, each with its own copy of the step to the next row;
		// the binary has the step once; known only from the bytes
		if (lastStepWasX)
		{
			if (!sideX)
			{
				row++;
				StartRow_00639790(spans[row]);
			}
		}
		else
		{
			if (!sideZ)
			{
				row++;
				StartRow_00639790(spans[row]);
			}
		}
	}
	int widen;
	if (type.width > 1)
	{
		if (sideX == 0)
		{
			if (mMinorDirection == 1 || mMinorDirection == 3)
				widen = 1 - type.width;
			else
				widen = type.width - 1;
		}
		else
		{
			if (mMinorDirection == 1 || mMinorDirection == 7)
				widen = 1 - type.width;
			else
				widen = type.width - 1;
		}
		for (row = 0; (unsigned int)row < mShortLength; row++)
		{
			Widen_00639790(spans[row], widen);
		}
	}
	if (type.length > 1)
	{
		if (sideX == 0)
		{
			if (mMinorDirection == 1 || mMinorDirection == 3)
				widen = 1 - type.length;
			else
				widen = type.length - 1;
		}
		else
		{
			if (mMinorDirection == 1 || mMinorDirection == 7)
				widen = 1 - type.length;
			else
				widen = type.length - 1;
		}
		if (mRowCount > mShortLength)
		{
			int first = mShortLength;
			// codegen-only: one test with || written as two arms with the same call
			if (first > 0)
				Widen_00639790(spans[first], widen);
			else if (spans[first].low == spans[first].high)
				Widen_00639790(spans[first], widen);
			unsigned int last = mRowCount - 1;
			for (row = mShortLength + 1; (unsigned int)row < last; row++)
			{
				Widen_00639790(spans[row], widen);
			}
			if (IsSingleCell_00639790(spans[last]))
			{
				Widen_00639790(spans[last], widen);
			}
		}
	}

	// codegen-only: resize(mRowCount) written out with both ends of the list named first; the same
	// operations, inferred from the register of the zeros (00639A15)
	std::vector<cSegment_00639790> &list = mSegments;
	std::vector<cSegment_00639790>::iterator stop = list.end();
	std::vector<cSegment_00639790>::iterator front = list.begin();
	cSegment_00639790 empty = {};
	unsigned int rowTotal = mRowCount;
	if (rowTotal < (unsigned int)(stop - front))
		list.erase(list.begin() + rowTotal, list.end());
	// codegen-only: equal arms, inferred from the registers of the span list, of mSegments and of its end
	else if (rowTotal > (unsigned int)(stop - front))
		list.insert(list.end(), rowTotal - (stop - front), empty);
	else
		list.insert(list.end(), rowTotal - (stop - front), empty);
	int cellCount = 0;
	int rowStep;
	if (sideX == 0)
		rowStep = (unsigned int)end.x > (unsigned int)start.x ? 1 : -1;
	else
		rowStep = (unsigned int)end.z > (unsigned int)start.z ? 1 : -1;
	for (row = 0; static_cast<unsigned int>(row) < mRowCount; row++)
	{
		const cSpan_00639790 &rowSpan = spans[row];
		cSegment_00639790 &segment = mSegments[row];
		int length = rowSpan.high - rowSpan.low + 1;
		// codegen-only: equal arms, inferred from the operand order at 0063A526
		if (cellCount < 0)
		{
			segment.first = cellCount;
		}
		else if (cellCount > 0)
		{
			segment.first = cellCount;
		}
		else
		{
			segment.first = cellCount;
		}
		segment.last = cellCount + length - 1;
		segment.field_0x08 = 0;
		cPoint_00639790 cell;
		if (sideX == 0)
		{
			cell.x = start.x + row * rowStep;
			for (int j = 0; j < length; j++)
			{
				cell.z = rowSpan.low + j;
				// codegen-only: equal arms, inferred from the operand order at 0063A38F and 0063A3BF
				if (sideX < 0)
				{
					mCells.push_back(cell);
				}
				else if (sideX > 0)
				{
					mCells.push_back(cell);
				}
				else
				{
					mCells.push_back(cell);
				}
			}
		}
		else
		{
			cell.z = start.z + row * rowStep;
			for (int j = 0; j < length; j++)
			{
				cell.x = rowSpan.low + j;
				mCells.push_back(cell);
			}
		}
		cellCount += length;
	}

	if (type.width > 1)
	{
		cRZAutoRefCount<cISC4Occupant> occupant;
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		cRZAutoRefCount<cISC4OccupantFilter> filter(new cNetworkToolFilter_00639790(mFilterOwner));
		int x1 = mCells[mSegments[0].first].x;
		int z1 = mCells[mSegments[0].first].z;
		int x2 = mCells[mSegments[0].last].x;
		int z2 = mCells[mSegments[0].last].z;
		bool hasFlagsA = false;
		bool hasFlagB = false;
		bool hasFlagsC = false;
		bool found1 = mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), x1, z1, filter);
		if (occupant)
		{
			if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
			{
				unsigned int flags = network->GetEdgeTypesFlag(networkType);
				hasFlagsA = (flags & 0x4000400) != 0;
				hasFlagB = (flags & 0x20000) != 0;
				hasFlagsC = (flags & 0x4040404) != 0;
			}
		}
		bool found2 = mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), x2, z2, filter);
		if (occupant)
		{
			if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
			{
				unsigned int flags = network->GetEdgeTypesFlag(networkType);
				hasFlagsA = hasFlagsA || (flags & 0x4000400);
				hasFlagB = hasFlagB || (flags & 0x20000);
				hasFlagsC = hasFlagsC || (flags & 0x4040404);
			}
		}
		if ((hasFlagsC || mRowCount <= mShortLength) && found1 != found2)
		{
			if (mRowCount > mShortLength && hasFlagsA)
			{
				if (hasFlagB)
				{
					x1 = mCells[mSegments[0].last].x;
					z1 = mCells[mSegments[0].last].z;
					x2 = mCells[mSegments[1].last].x;
					z2 = mCells[mSegments[1].last].z;
					found1 = mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), x1, z1, filter);
					found2 = mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), x2, z2, filter);
				}
				else
				{
					x2 = mCells[mSegments[1].first].x;
					z2 = mCells[mSegments[1].first].z;
					found2 = mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), x2, z2, filter);
				}
			}
			if (found1 != found2)
			{
				int dx = found1 ? x1 - x2 : x2 - x1;
				int dz = found1 ? z1 - z2 : z2 - z1;
				int fromZ = found1 ? z1 : z2;
				int fromX = found1 ? x1 : x2;
				if (mOccupantManager->GetFirstOccupantByStandardCityCell(occupant.AsPPVoid(), fromX + dx, fromZ + dz, filter) && (dx != 0 || dz != 0))
				{
					int count = mCells.size();
					int lastX = mCells[count - 1].x + dx;
					int lastZ = mCells[count - 1].z + dz;
					if (lastX >= 0 && lastX < mCityWidth && lastZ >= 0 && lastZ < mCityHeight)
					{
						for (int i = 0; i < count; i++)
						{
							mCells[i].x += dx;
							mCells[i].z += dz;
						}
					}
					start.x += dx;
					start.z += dz;
					end.x += dx;
					end.z += dz;
				}
			}
		}
	}

	if (type.width == 1 && (mRowCount > 2 || (mRowCount == mShortLength && mRowCount > 1)))
	{
		cRZAutoRefCount<cISC4OccupantFilter> filter(new cNetworkToolFilter_00639790(mFilterOwner));
		// extend the front by one row
		int dx, dz;
		if (mRowCount == mShortLength)
		{
			dx = mCells[mSegments[0].first].x - mCells[mSegments[1].first].x;
			dz = mCells[mSegments[0].first].z - mCells[mSegments[1].first].z;
		}
		else
		{
			dx = mCells[mSegments[1].first].x - mCells[mSegments[2].first].x;
			dz = mCells[mSegments[1].first].z - mCells[mSegments[2].first].z;
		}
		unsigned int newX = mCells[mSegments[0].first].x + dx;
		unsigned int newZ = mCells[mSegments[0].first].z + dz;
		if (newX < mCityWidth && newZ < mCityHeight && vfn_0x100_00639790() && vfn_0x104_00639790(newX, newZ))
		{
			bool replaced = false;
			bool noneYet = false;
			if (mShortLength == 0)
			{
				if (mSegments[0].first == mSegments[0].last)
				{
					mCells[mSegments[0].first].x = newX;
					mCells[mSegments[0].first].z = newZ;
					replaced = true;
					noneYet = true;
				}
				else
					noneYet = true;
			}
			// codegen-only: ? 1 : 0 on a bool, here and below; known only from the bytes
			int index = replaced ? 1 : 0;
			const cSegment_00639790 &source_ = mSegments[index];
			int count = source_.last - source_.first + 1;
			int source = mSegments[index].last;
			for (int i = 0; i < count; i++)
			{
				cPoint_00639790 cell;
				cell.x = mCells[source].x + dx;
				cell.z = mCells[source].z + dz;
				mCells.insert(mCells.begin() + index, cell);
			}
			for (int j = index; j < mRowCount; j++)
			{
				mSegments[j].first += count;
				mSegments[j].last += count;
			}
			cSegment_00639790 segment;
			segment.first = index;
			segment.last = index + count - 1;
			segment.field_0x08 = mSegments[0].field_0x08;
			mSegments.insert(mSegments.begin() + index, segment);
			if (!noneYet)
				mShortLength++;
			mRowCount++;
		}

		// extend the back by one row
		int last = mSegments.size() - 1;
		if (mRowCount == mShortLength)
		{
			dx = mCells[mSegments[last].first].x - mCells[mSegments[last - 1].first].x;
			dz = mCells[mSegments[last].first].z - mCells[mSegments[last - 1].first].z;
		}
		else
		{
			dx = mCells[mSegments[last - 1].first].x - mCells[mSegments[last - 2].first].x;
			dz = mCells[mSegments[last - 1].first].z - mCells[mSegments[last - 2].first].z;
		}
		newX = mCells[mSegments[last].first].x + dx;
		newZ = mCells[mSegments[last].first].z + dz;
		if (newX < mCityWidth && newZ < mCityHeight && vfn_0x100_00639790() && vfn_0x104_00639790(newX, newZ))
		{
			bool replaced = false;
			bool noneYet = false;
			if (mShortLength == 0)
			{
				noneYet = true;
				if (mSegments.back().first == mSegments.back().last)
				{
					mCells[mSegments.back().first].x = newX;
					mCells[mSegments.back().first].z = newZ;
					replaced = true;
				}
			}
			int index = replaced ? 1 : 0;
			const cSegment_00639790 &segment = mSegments[mRowCount - index - 1];
			int count = segment.last - segment.first + 1;
			int source = mSegments[mRowCount - index - 1].first;
			for (int i = 0; i < count; i++, source++)
			{
				cPoint_00639790 cell;
				cell.x = mCells[source].x + dx;
				cell.z = mCells[source].z + dz;
				mCells.insert(mCells.end() - index, cell);
			}
			for (int j = mSegments.size() - index; j < mRowCount; j++)
			{
				mSegments[j].first += count;
				mSegments[j].last += count;
			}
			cSegment_00639790 added;
			added.first = mCells.size() - count - index;
			added.last = mCells.size() - index - 1;
			added.field_0x08 = mSegments[0].field_0x08;
			mSegments.insert(mSegments.end() - index, added);
			if (!noneYet)
				mShortLength++;
			mRowCount++;
		}
		// codegen-only: cleared before the end of the block; known only from the bytes
		filter = 0;   // the original releases it from a second register here (0063A60E), as an assignment does
	}
}
#pragma code_seg()
