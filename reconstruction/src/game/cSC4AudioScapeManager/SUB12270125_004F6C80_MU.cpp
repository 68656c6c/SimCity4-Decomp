#include <float.h>
#include "cSC4AudioScapeManager.h"

// The page of gAudioScapePool has a name of its own here, 0x00B098AC.
struct cBlockPool_004F6C80
{
	int field_0x0;
	int field_0x4;
	void *freeList;                      // +0x08
	int usedCount;                       // +0x0c
};
extern cBlockPool_004F6C80 *DAT_00b098ac_004F6C80;

inline void *cSC4AudioScapeManager::tGroup::operator new(size_t)
{
	void *block = DAT_00b098ac_004F6C80->freeList;
	if (block == 0)
		block = gAudioScapePool.TakeBlock();
	DAT_00b098ac_004F6C80->freeList = *static_cast<void **>(block);
	DAT_00b098ac_004F6C80->usedCount++;
	return block;
}

// Puts an instance into the nearest group of a layer, or into a new group.
#pragma code_seg(".text$004F6C80")
bool cSC4AudioScapeManager::_AddInstanceToCorrectGroup(tLayer *layer, tSoundDef *sound, tInstance *instance, const cS3DVector3 &position, float, bool create)
{
	if (!layer)
		return false;
	float best = FLT_MAX;
	tGroup *group = 0;
	std::list<tGroup *>::iterator last = layer->mGroups.end();
	for (std::list<tGroup *>::iterator it = layer->mGroups.begin(); it != last; ++it)
	{
		tGroup *candidate = *it;
		float distance = (position - candidate->mCenter).Length();
		if (!(distance > candidate->mRadius) && distance < best)
		{
			best = distance;
			group = candidate;
		}
	}
	if (!create)
		return false;
	if (!group)
	{
		group = new tGroup;
		group->mRadius = layer->mRadius;
		group->mCenter = position;
		layer->mGroups.push_back(group);
		layer->mGroupCount++;
	}
	if (layer->KeepsInstances())
	{
		group->mInstances.push_back(instance);
		group->mInstanceCount++;
	}
	group->CenterAddPosition(position);
	group->mUseCount++;
	_UpdateLayerGroup(layer, sound, group);
	return true;
}
#pragma code_seg()
