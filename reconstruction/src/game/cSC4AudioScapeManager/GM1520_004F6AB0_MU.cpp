#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F6AB0")
void cSC4AudioScapeManager::_UpdateLayerGroup(tLayer *layer, tSoundDef *sound, tGroup *group)
{
	if (group)
	{
		if (sound)
			group->HandleSound(sound);
		group->HandleSounds(layer);
	}
}
#pragma code_seg()
