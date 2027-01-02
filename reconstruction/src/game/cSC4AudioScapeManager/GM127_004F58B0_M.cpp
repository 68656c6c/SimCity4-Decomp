#include "cSC4AudioScapeManager.h"

inline void *cSC4AudioScapeManager::tGroup::operator new(size_t) { return gAudioScapePool.Take(); }

#pragma code_seg(".text$004F58B0")
bool cSC4AudioScapeManager::FindLayer(uint32_t layerID, tLayer **layer)
{
	mLayerSection.Lock();
	for (std::list<tLayer *>::iterator it = mLayers.begin(), last = mLayers.end(); it != last; ++it)
	{
		tLayer *candidate = *it;
		*layer = candidate;
		if (candidate->mID == layerID)
		{
			mLayerSection.Unlock();
			return true;
		}
	}
	mLayerSection.Unlock();
	return false;
}
#pragma code_seg()

// Collects the groups of the first layer that touch a group of the second one: copies them into a layer of its own and hands that on.
#pragma code_seg(".text$004F7850")
bool cSC4AudioScapeManager::GetDistributedGroupPositionsAvgIntersected(uint32_t layerID, uint32_t otherLayerID, SC4Rect<float> &rect, cS3DVector3 *positions,
	int32_t &count, int32_t &total, bool clip)
{
	tLock lock(&mLayerSection);
	tLayer *first;
	tLayer *second;
	if (!FindLayer(layerID, &first))
	{
		count = 0;
		return false;
	}
	if (!FindLayer(otherLayerID, &second))
	{
		count = 0;
		return false;
	}
	tLayer *common = new tLayer;
	common->mRadius = first->mRadius;
	for (std::list<tGroup *>::iterator it = first->mGroups.begin(), last = first->mGroups.end(); it != last; ++it)
		(*it)->mUseCount = 0;
	int remaining = first->mGroupCount;
	std::list<tGroup *>::iterator secondIt = second->mGroups.begin(), secondEnd = second->mGroups.end();
	while (remaining != 0)
	{
		if (secondIt == secondEnd)
			break;
		tGroup *target = *secondIt;
		std::list<tGroup *>::iterator firstIt = first->mGroups.begin(), firstEnd = first->mGroups.end();
		while (remaining != 0)
		{
			if (firstIt == firstEnd)
				break;
			tGroup *source = *firstIt;
			if (source->mUseCount == 0)
			{
				float dx = target->mCenter.x - source->mCenter.x;
				float dy = target->mCenter.y - source->mCenter.y;
				float dz = target->mCenter.z - source->mCenter.z;
				float distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
				if (distance < second->mRadius + first->mRadius)
				{
					tGroup *copy = new tGroup;
					copy->mRadius = common->mRadius;
					copy->mCenter = source->mCenter;
					common->mGroups.push_back(copy);
					common->mInstanceCount++;
					common->mGroupCount++;
					source->mUseCount++;
					--remaining;
				}
			}
			++firstIt;
		}
		++secondIt;
	}
	bool result = _GetDistributedGroupPositionsAvg(common, rect, positions, count, total, clip);
	common->Clear();
	delete common;
	return result;
}
#pragma code_seg()

#pragma code_seg(".text$004F5E30")
bool cSC4AudioScapeManager::RegisterLayerSound(uint32_t layerID, uint32_t soundID, bool a3, int32_t a4, int32_t minInstances, int32_t maxInstances)
{
	mLayerSection.Lock();
	tLayer *layer;
	if (!FindLayer(layerID, &layer))
	{
		mLayerSection.Unlock();
		return false;
	}
	for (std::list<tSoundDef *>::iterator it = layer->mSounds.begin(); it != layer->mSounds.end(); ++it)
	{
		if ((*it)->soundID == soundID)
		{
			mLayerSection.Unlock();
			return false;
		}
	}
	tSoundDef *sound = new tSoundDef;
	sound->field_0x10 = a3;
	sound->field_0x08 = a4;
	sound->soundID = soundID;
	sound->minInstances = minInstances;
	sound->maxInstances = maxInstances;
	layer->mSounds.push_back(sound);
	mLayerSection.Unlock();
	return true;
}
#pragma code_seg()
