#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5610")
bool _PostStart(uint32_t soundID, uint32_t playingID, bool, uint32_t volume)
{
	if (gSndSys == 0)
		return false;
	gSndSys->PostEvent(0xEA451903, soundID, playingID, 0, 0);
	gSndSys->PostEvent(0x4A451915, playingID, volume, 0, 0);
	return true;
}
#pragma code_seg()
