#include <algorithm>
#include <stdlib.h>
#include "GameVector.h"
#include "RandomIterator.h"

extern int16_t DAT_00a8f5f0_0049D1C0[];   // primes, ten for each of the seven ranges of the number of cells

#pragma code_seg(".text$0049D1C0")
void RandomIterator::Reset(bool shuffle)
{
	mCellCount = mRect.Height() * mRect.Width();
	mState = 1;
	mIndex = 0;
	if (!mbUseStep)
	{
		if (mCells.size() != mCellCount)
		{
			ResizeVector(mCells, mCellCount, uint16_t());
			mbRectChanged = true;
		}
		if (mbRectChanged)
		{
			int32_t i = 0;
			for (int32_t x = mRect.left, lastX = mRect.right; x <= lastX; x++)
			{
				for (int32_t z = mRect.top, lastZ = mRect.bottom; z <= lastZ; z++)
				{
					mCells[i] = (uint8_t)x << 8 | (uint8_t)z;
					i++;
				}
			}
		}
		if (shuffle)
			std::random_shuffle(mCells.begin(), mCells.end());
	}
	else
	{
		uint32_t i;
		if (mCellCount < 29)
			i = 0;
		else if (mCellCount < 71)
			i = 10;
		else if (mCellCount < 113)
			i = 20;
		else if (mCellCount < 857)
			i = 30;
		else if (mCellCount < 3259)
			i = 40;
		else if (mCellCount < 12227)
			i = 50;
		else
		{
			if (mCellCount >= 130444)
				mCellCount = 130444;
			i = 60;
		}
		while (DAT_00a8f5f0_0049D1C0[i] < mCellCount / 4)
			i++;
		while (mCellCount % DAT_00a8f5f0_0049D1C0[i] == 0 && i < 70)
			i++;
		mStep = DAT_00a8f5f0_0049D1C0[i];
		if (shuffle)
			mCurrent = rand() % mCellCount;
	}
}
#pragma code_seg()
