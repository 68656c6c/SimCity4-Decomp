#include <new>
#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F7300")
bool cSC4AudioScapeManager::InsertInstance(uint32_t layerID, uint32_t soundID, bool flag, uint32_t instanceID, const cS3DVector3 &position, float radius)
{
	tLock lock(&mLayerSection);
	for (std::list<tLayer *>::iterator it = mLayers.begin(); it != mLayers.end(); ++it)
	{
		tLayer *layer = *it;
		if (layer->mID == layerID)
		{
			tSoundDef newSound;
			newSound.field_0x10 = flag;
			newSound.radius = radius;
			newSound.soundID = soundID;
			tSoundDef *sound = 0;
			if (soundID != 0)
				sound = &newSound;
			tInstance *instance = 0;
			if (layer->KeepsInstances())
			{
				if (!IsNewInstance(layer, instanceID))
					return false;
				instance = new (gAudioScapePool.Take()) tInstance;
				instance->id = instanceID;
				instance->position = position;
			}
			if (!_AddInstanceToCorrectGroup(layer, sound, instance, position, radius, true))
			{
				if (instance)
					gAudioScapePool.Free(instance);
				return false;
			}
			layer->mInstanceCount++;
			return true;
		}
	}
	if (!CreateLayer(cRZString("nameless"), layerID, 1, 50.0f))
		return false;
	return InsertInstance(layerID, instanceID, position, radius);
}
#pragma code_seg()
