#include "SC4CellRegion.h"

#pragma code_seg(".text$006BB570")
template <> SC4CellRegion<int32_t>::SC4CellRegion(const SC4CellRegion<int32_t> &other) : mBounds(other.mBounds), mCells(other.mCells) {}
#pragma code_seg()
