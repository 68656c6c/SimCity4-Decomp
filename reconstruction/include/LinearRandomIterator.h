#ifndef SC4_LINEARRANDOMITERATOR_H
#define SC4_LINEARRANDOMITERATOR_H
#include <vector>
#include "gzcom.h"

// Visits the numbers 0 .. count - 1 once each, in random order: from a shuffled list of the numbers, or with a fixed step through them.
// 0x20 bytes; the counterpart of RandomIterator for a single index. The layout is that of Reset (0x005CF610) and GetNext (0x005CBD90),
// which use every member. On the Mac, 0x005CF610 is probably LinearRandomIterator::Reset(bool) (names/mac64_pairs.tsv). The other names
// follow RandomIterator.h.
class LinearRandomIterator
{
public:
	// Two constructors, both inferred from functions that have them expanded: no function of its own is known. mbUseStep, mbCountChanged and
	// mCount have no value after the first: 0x006AF150 stores them only after a call that follows the constructor. The second sets
	// mbUseStep before mStep, as 0x007184E0 does; the first with SetUseStep(true) stores them the other way round there.
	LinearRandomIterator()
		: mState(1), mIndex(0), mCurrent(0), mStep(1)
	{
	}
	explicit LinearRandomIterator(bool useStep)
		: mState(1), mbUseStep(useStep), mIndex(0), mCurrent(0), mStep(1)
	{
	}

	void SetCount(int32_t count)
	{
		mCount = count;
		mbCountChanged = true;
	}
	void SetUseStep(bool useStep)
	{
		mbUseStep = useStep;
		mbCountChanged = true;
	}
	void Reset(bool shuffle);   // 0x005CF610

	// The next number, false after the last one. 0x005CBD90. Inline, because 0x005CF790, 0x005CFA60 and 0x005CFC40 have it expanded.
	bool GetNext(int32_t &value)
	{
		if (mState == 2)
			return false;
		if (!mbUseStep)
		{
			if (mIndex < (int32_t)mNumbers.size())
			{
				value = mNumbers[mIndex++];
				return true;
			}
		}
		else if (mIndex < mCount)
		{
			mCurrent += mStep;
			mCurrent %= mCount;
			mIndex++;
			value = mCurrent;
			return true;
		}
		mState = 2;
		return false;
	}

private:
	uint8_t mState;                  // 1 = running, 2 = finished
	bool mbUseStep;                  // step through the numbers, without the list
	bool mbCountChanged;             // the list must be rebuilt
	std::vector<int32_t> mNumbers;   // +0x04
	int32_t mCount;                  // +0x10
	int32_t mIndex;                  // +0x14, how many numbers were visited
	int32_t mCurrent;                // +0x18, the last number with mbUseStep
	int32_t mStep;                   // +0x1C
};

#endif
