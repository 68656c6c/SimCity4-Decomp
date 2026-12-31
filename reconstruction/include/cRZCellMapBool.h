#ifndef SC4_CRZCELLMAPBOOL_H
#define SC4_CRZCELLMAPBOOL_H

#include "gzcom.h"

// One bit for each cell, a column of 32-bit words for each x. Vtable 0x00A86364.
class cRZCellMapBool
{
public:
	uint32_t Width() const { return mWidth; }
	uint32_t Height() const { return mHeight; }
	bool IsValid(uint32_t x, uint32_t z) const { return x < mWidth && z < mHeight; }
	bool GetValue(uint32_t x, uint32_t z) const
	{
		uint32_t index = z >> 5;
		uint32_t mask = 1 << (z & 31);
		return (mData[x][index] & mask) != 0;
	}
	// The word index stands in a local: 0x006BAEE0 keeps it and uses it with every column.
	void SetValue(uint32_t x, uint32_t z, const bool &value)
	{
		uint32_t index = z >> 5;
		if (value)
			mData[x][index] |= 1 << (z & 31);
		else
			mData[x][index] &= ~(1 << (z & 31));
	}
	// 0x004422A0. It stays a call, but its body is visible in the original: cl knows in 0x005C5140 and 0x006BAEE0 that no pointer to
	// a local map is kept.
	cRZCellMapBool(uint32_t width, uint32_t height, const bool &fill) : mWidth(width), mHeight(height)
	{
		mWordsPerColumn = (height & 31) ? (height >> 5) + 1 : height >> 5;
		mData = new uint32_t *[width];
		for (uint32_t x = 0; x < mWidth; ++x)
			mData[x] = new uint32_t[mWordsPerColumn];
		Fill(fill);
	}
	cRZCellMapBool(const cRZCellMapBool &o) : mWidth(0), mHeight(0), mData(0) { *this = o; }
	cRZCellMapBool &operator=(const cRZCellMapBool &o);   // 0x006BA840
	virtual ~cRZCellMapBool() { DestroyData(); }
	void DestroyData()                                              // 0x441A60
	{
		if (mData)
		{
			for (uint32_t i = 0; i < mWidth; ++i)
				delete[] mData[i];
			delete[] mData;
		}
	}
	void Fill(const bool &value)   // 0x00441AA0
	{
		if (!value)
		{
			for (uint32_t x = 0; x < mWidth; ++x)
				for (uint32_t i = 0; i < mWordsPerColumn; ++i)
					mData[x][i] = 0;
		}
		else
		{
			for (uint32_t x = 0; x < mWidth; ++x)
				for (uint32_t i = 0; i < mWordsPerColumn; ++i)
					mData[x][i] = 0xffffffff;
		}
	}
	// The original reads all members before the first store (0x005C5140, 0x006BAEE0).
	void Swap(cRZCellMapBool &other)
	{
		uint32_t width = mWidth;
		uint32_t height = mHeight;
		uint32_t wordsPerColumn = mWordsPerColumn;
		uint32_t **data = mData;
		mWidth = other.mWidth;
		mHeight = other.mHeight;
		mWordsPerColumn = other.mWordsPerColumn;
		mData = other.mData;
		other.mWidth = width;
		other.mHeight = height;
		other.mWordsPerColumn = wordsPerColumn;
		other.mData = data;
	}
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;   // 32 cells per word
	uint32_t **mData;
};

#endif
