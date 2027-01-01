#include <vector>
#include "gzcom.h"

// Private copy of the shared LinearRandomIterator: GetNext is inline there, and a copy of an inline method does not get the address 0x005CBD90.
class cSequence_005CBD90
{
public:
	bool GetNext(int &value);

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

#pragma code_seg(".text$005CBD90")
bool cSequence_005CBD90::GetNext(int &value)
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
#pragma code_seg()
