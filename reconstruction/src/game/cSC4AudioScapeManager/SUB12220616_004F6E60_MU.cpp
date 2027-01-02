#include "cSC4AudioScapeManager.h"

// Fills in the centres of the groups of a layer. If there are more groups than the caller has room for, it lays a grid over the rectangle and gives the
// average of each cell with a group in it. positions[i] belongs to cell i: a cell without a group leaves a gap, which count does not include.
#pragma code_seg(".text$004F6E60")
bool cSC4AudioScapeManager::_GetDistributedGroupPositionsAvg(tLayer *layer, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &count, int32_t &total, bool clip)
{
	tLock lock(&mLayerSection);
	int groupCount = layer->mGroupCount;
	if (groupCount == 0)
	{
		count = 0;
		total = 0;
		return false;
	}
	total = layer->mInstanceCount;
	int capacity = count;
	if (groupCount <= capacity)
	{
		count = 0;
		for (std::list<tGroup *>::iterator it = layer->mGroups.begin(), last = layer->mGroups.end(); it != last; ++it)
		{
			const tGroup *group = *it;
			if (clip)
			{
				float x = group->mCenter.x;
				float z = group->mCenter.z;
				if (!(x >= rect.left && z >= rect.top && x <= rect.right && z <= rect.bottom))
				{
					continue;
				}
			}
			const cS3DVector3 *center = &group->mCenter;
			positions[count++] = *center;
		}
		return true;
	}
	int side = (int)(float)sqrt((double)capacity);
	int cellSizeX = (int)((rect.right - rect.left) / (float)side);
	int cellSizeZ = (int)((rect.bottom - rect.top) / (float)side);
	int cellCount = side * side;
	if (cellCount > mSortingBins.size())
	{
		mSortingBins.resize(cellCount);
	}
	int i;
	for (i = 0; i < cellCount; i++)
	{
		mSortingBins.begin()[i].sum = cS3DVector3(0.0f, 0.0f, 0.0f);
		mSortingBins.begin()[i].count = 0;
	}
	for (std::list<tGroup *>::iterator it = layer->mGroups.begin(), last = layer->mGroups.end(); it != last; ++it)
	{
		const cS3DVector3 *center = &(*it)->mCenter;
		float x = center->x;
		float z = center->z;
		if (clip)
		{
			if (!(x >= rect.left && z >= rect.top && x <= rect.right && z <= rect.bottom))
			{
				continue;
			}
		}
		int index = (int)((z - rect.top) / cellSizeZ) * side + (int)((x - rect.left) / cellSizeX);
		if (index < cellCount)
		{
			mSortingBins.begin()[index].sum += *center;
			mSortingBins.begin()[index].count++;
		}
	}
	count = 0;
	for (i = 0; i < cellCount; i++)
	{
		if (mSortingBins.begin()[i].count != 0)
		{
			positions[i] = mSortingBins.begin()[i].sum * (1.0f / mSortingBins.begin()[i].count);
			++count;
		}
	}
	return true;
}
#pragma code_seg()
