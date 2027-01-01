#ifndef SC4_RANDOMITERATOR_H
#define SC4_RANDOMITERATOR_H
#include <vector>
#include "gzcom.h"
#include "SC4Rect.h"

class cIGZIStream;
class cIGZOStream;

// Visits every cell of a rectangle once, in random order: from a shuffled list of the cells, or with a fixed step through their numbers.
// 0x30 bytes. The layout is that of the constructor 0x0049CF50 and of the savegame functions 0x005DAB70 and 0x005DB280, which write and
// read every member. RandomIterator, Reset and the two operators are names of the Mac builds (names/mac64_pairs.tsv: 0x0049D1C0,
// 0x005DB280; names/mac64_pairs_2.tsv: 0x005DAB70). On the Mac, 0x0049CB10 is probably GetNext. The other names are ours.
class RandomIterator
{
public:
	RandomIterator()   // 0x0049CF50
		: mState(1), mbUseStep(true), mbRectChanged(true), mRect(0, 0, 0, 0), mCellCount(0), mIndex(0), mCurrent(0), mStep(1)
	{
	}

	// Inferred from 0x006EE110, which has it expanded: no function of its own is known.
	RandomIterator(const SC4Rect<int32_t> &area, bool useStep)
		: mState(1), mCellCount(0), mIndex(0), mCurrent(0), mStep(1)
	{
		mbUseStep = useStep;
		SetArea(area);
		Reset(true);
	}

	void SetArea(const SC4Rect<int32_t> &area)   // 0x0049C820
	{
		mRect = area;
		if (mRect.right < mRect.left)
			mRect.right = mRect.left;
		if (mRect.bottom < mRect.top)
			mRect.bottom = mRect.top;
		mbRectChanged = true;
	}
	void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)   // 0x0049C860
	{
		mRect = SC4Rect<int32_t>(left, top, right, bottom);
		if (mRect.right < mRect.left)
			mRect.right = mRect.left;
		if (mRect.bottom < mRect.top)
			mRect.bottom = mRect.top;
		mbRectChanged = true;
	}
	void SetUseStep(bool useStep)
	{
		if (mbUseStep != useStep)
		{
			mbUseStep = useStep;
			mbRectChanged = true;
		}
	}
	bool IsFinished() const { return mState == 2; }
	void Reset(bool shuffle);   // 0x0049D1C0

	// The next cell, false after the last one. 0x0049CB10. Inline, because the callers know that x and z do not escape: with a declaration
	// only, cl keeps the coordinates in memory in 0x006E63C0 and gives them slots of their own in 0x006EE110 and 0x006F6A70.
	bool GetNext(int32_t *x, int32_t *z)
	{
		if (mState == 2)
			return false;
		if (!mbUseStep)
		{
			int32_t size = mCells.size();
			if (mIndex < size)
			{
				uint16_t cell = mCells[mIndex++];
				*x = (uint8_t)(cell >> 8);
				*z = (uint8_t)cell;
				if (mIndex == size)
					mState = 2;
				return true;
			}
		}
		else if (++mIndex <= mCellCount)
		{
			mCurrent = (mStep + mCurrent) % mCellCount;
			*x = mCurrent % mRect.Width() + mRect.left;
			*z = mCurrent / mRect.Width() + mRect.top;
			if (mIndex == mCellCount)
				mState = 2;
			return true;
		}
		mState = 2;
		return false;
	}

private:
	friend cIGZOStream &operator<<(cIGZOStream &stream, const RandomIterator &iterator);   // 0x005DAB70
	friend cIGZIStream &operator>>(cIGZIStream &stream, RandomIterator &iterator);         // 0x005DB280

	uint8_t mState;                 // 1 = running, 2 = finished
	bool mbUseStep;                 // step through the numbers of the cells, without the list
	bool mbRectChanged;             // the list must be rebuilt
	SC4Rect<int32_t> mRect;         // +0x04
	int32_t mCellCount;             // +0x14
	std::vector<uint16_t> mCells;   // +0x18, x in the high byte and z in the low byte
	int32_t mIndex;                 // +0x24, number of cells visited
	int32_t mCurrent;               // +0x28, number of the last cell with mbUseStep
	int32_t mStep;                  // +0x2C
};

#endif
