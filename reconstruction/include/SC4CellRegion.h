#ifndef SC4_SC4CELLREGION_H
#define SC4_SC4CELLREGION_H

#include "SC4Rect.h"
#include "cRZCellMapBool.h"

// A rectangle of city cells and one bit for each of them. The shared interfaces declare it; this is its definition.
// The name is that of the Mac build (names/mac64_pairs.tsv, for example 0x004DD780 cSC4ZoneManager::PlaceZone). The names of
// the members and of the methods are ours. The addresses are those for int.
template <class T> class SC4CellRegion
{
public:
	SC4CellRegion(const SC4Rect<T> &bounds, bool fill) : mBounds(bounds), mCells(bounds.Width(), bounds.Height(), fill) {}   // 0x00442640, visible: declared only, 0x0073FE70 has other registers
	SC4CellRegion(const SC4CellRegion &other);   // 0x006BB570

	bool Contains(T x, T z) const   // 0x00466610; value stands first: behind the coordinates, 0x0072A2A0 comes out shorter
	{
		bool value = false;
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		if (mCells.IsValid(column, row))
			value = mCells.GetValue(column, row);
		return value;
	}
	void SetCell(T x, T z, bool value)
	{
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		mCells.SetValue(column, row, value);
	}
	int GetCellCount() const { return mBounds.Width() * mBounds.Height(); }
	// Makes the region large enough for cells and sets or clears all of them. 0x005C5140, on the Mac probably SetRectInclusion.
	void AddRect(const SC4Rect<T> &cells, bool value);
	// Grows the region by one cell in every direction, with corners == 1 also over the corners. 0x006BAEE0, on the Mac probably Inflate.
	void Grow(int corners);

	SC4Rect<T> mBounds;
	cRZCellMapBool mCells;   // +0x10, vtable 0x00A86364
};

#endif
