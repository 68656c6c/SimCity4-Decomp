#include <list>

class cSC4VertexHtConstraintSatisfier_0065F930
{
public:
	// Limits on a combination of the heights of two vertices: A + B in mSums, A - 2 * B in mDifferences.
	struct tPairConstraint_0065F930
	{
		long mVertexA, mVertexB;
		float mLow, mHigh;
	};

	// |A - 2 * B + C| <= mLimit: B is the middle one of three vertices in a row.
	struct tSmoothnessConstraint_0065F930
	{
		long mVertexA, mVertexB, mVertexC;
		float mLimit;
	};

	// 0x0065E930, body as in the matched function; it takes the address of a local of the function below.
	bool AddDifference_0065F930(const tPairConstraint_0065F930 *limits)
	{
		std::list<tPairConstraint_0065F930>::iterator it;
		for (it = mDifferences.begin(); it != mDifferences.end(); ++it)
		{
			if (it->mVertexA == limits->mVertexA && it->mVertexB == limits->mVertexB)
			{
				if (limits->mHigh < it->mHigh) it->mHigh = limits->mHigh;
				if (limits->mLow > it->mLow) it->mLow = limits->mLow;
				return it->mHigh >= it->mLow;
			}
		}
		mDifferences.push_back(*limits);
		return true;
	}

	// 0x0065E9E0, body as in the matched function
	bool AddSum_0065F930(const tPairConstraint_0065F930 *limits)
	{
		std::list<tPairConstraint_0065F930>::iterator it;
		for (it = mSums.begin(); it != mSums.end(); ++it)
		{
			if ((it->mVertexA == limits->mVertexA && it->mVertexB == limits->mVertexB) || (it->mVertexA == limits->mVertexB && it->mVertexB == limits->mVertexA))
			{
				if (limits->mHigh < it->mHigh) it->mHigh = limits->mHigh;
				if (limits->mLow > it->mLow) it->mLow = limits->mLow;
				return it->mHigh >= it->mLow;
			}
		}
		mSums.push_back(*limits);
		return true;
	}

	bool ApplyHeightToTriples(long vertex, float height);

private:
	unsigned char pad_0x00[0x44];
	std::list<tSmoothnessConstraint_0065F930> mTriples;      // +0x44
	std::list<tPairConstraint_0065F930> mSums;         // +0x48
	std::list<tPairConstraint_0065F930> mDifferences;  // +0x4C
};

#pragma code_seg(".text$0065F930")
bool cSC4VertexHtConstraintSatisfier_0065F930::ApplyHeightToTriples(long vertex, float height)
{
	std::list<tSmoothnessConstraint_0065F930>::iterator it = mTriples.begin();
	while (it != mTriples.end())
	{
		tPairConstraint_0065F930 difference;
		if (it->mVertexA == vertex)
		{
			difference.mVertexA = it->mVertexC;
			difference.mVertexB = it->mVertexB;
			difference.mLow = -it->mLimit - height;
			difference.mHigh = it->mLimit - height;
			if (!AddDifference_0065F930(&difference))
				return false;
			mTriples.erase(it++);
		}
		else if (it->mVertexB == vertex)
		{
			tPairConstraint_0065F930 sum = { it->mVertexA, it->mVertexC, height * 2 - it->mLimit, height * 2 + it->mLimit };
			if (!AddSum_0065F930(&sum))
				return false;
			mTriples.erase(it++);
		}
		else if (it->mVertexC == vertex)
		{
			difference.mVertexA = it->mVertexA;
			difference.mVertexB = it->mVertexB;
			difference.mLow = -it->mLimit - height;
			difference.mHigh = it->mLimit - height;
			if (!AddDifference_0065F930(&difference))
				return false;
			mTriples.erase(it++);
		}
		else
			++it;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
