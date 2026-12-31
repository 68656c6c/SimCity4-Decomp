#ifndef SC4_CRZCELLMAPBOOL_H
#define SC4_CRZCELLMAPBOOL_H

#include "gzcom.h"

// other calls. The constructor matches 0x442640; AddRect follows the code at 0x5C5140 (not byte-verified here).
class cRZCellMapBool
{
public:
	bool IsValid(uint32_t x, uint32_t z) const { return x < mWidth && z < mHeight; }
	bool GetValue(uint32_t x, uint32_t z) const { return (mData[x][z >> 5] & (1 << (z & 31))) != 0; }
	void SetValue(uint32_t x, uint32_t z, bool value)
	{
		uint32_t index = z >> 5;
		if (value)
			mData[x][index] |= 1 << (z & 31);
		else
			mData[x][index] &= ~(1 << (z & 31));
	}
	cRZCellMapBool &operator=(const cRZCellMapBool &o);
	cRZCellMapBool(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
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
	bool Get(uint32_t x, uint32_t y) const { return (mData[x][y >> 5] & (1 << (y & 0x1f))) != 0; }
	void Set(uint32_t x, uint32_t y, bool value)
	{
		uint32_t &word = mData[x][y >> 5];
		if (value)
			word |= 1 << (y & 0x1f);
		else
			word &= ~(1 << (y & 0x1f));
	}
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mData;
};

#endif
