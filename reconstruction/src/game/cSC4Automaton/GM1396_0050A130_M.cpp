#include "cIGZSndSys.h"
#include "cISC4AutomataManager.h"
#include "cSC4Automaton.h"

class cSC4AudioSoundManager;

// the view utilities, as far as they are needed here
struct tViewState
{
	char pad_0x00[0xc];
	uint32_t zoom;   // +0x0c
};

cSC4AudioSoundManager *FUN_004bb9e0();   // SFX::SoundManager()
uint32_t FUN_004f7bb0();   // cSC4AudioSoundManager::GenerateNewInstanceId(), static
cIGZSndSys *FUN_00913c9e();

extern float DAT_00b21ba4;   // fill value of an unset vector component
extern cISC4AutomataManager *DAT_00b43d44;
extern tViewState *DAT_00b43dd8;

#pragma code_seg(".text$0050A130")
void cSC4Automaton::UpdateActiveSound(float elapsed)
{
	if (FUN_00913c9e() == 0)
		return;
	uint32_t count = sounds.size();
	if (count == 0)
		return;
	if ((timeSinceSoundUpdate = elapsed + timeSinceSoundUpdate) > 100.0f)
	{
		timeSinceSoundUpdate = 0;
		uint32_t zoom = DAT_00b43dd8->zoom;
		if (zoom >= count)
			zoom = count - 1;
		uint32_t sound;
		if (!activeSoundEnabled || DAT_00b43d44->IsDrivingMode())
			sound = 0;
		else
			sound = sounds[zoom];
		if (activeSoundHandle != 0)
		{
			if (sound != activeSound)
			{
				FUN_00913c9e()->PostEvent(0x6a451908, activeSoundHandle, 0, 0, 0);
				activeSoundHandle = 0;
				activeSound = 0;
			}
			if (activeSoundHandle)
				goto move;
		}
		if (sound != 0)
		{
			FUN_004bb9e0();
			activeSoundHandle = FUN_004f7bb0();
			activeSound = sound;
			FUN_00913c9e()->PostEvent(0xea451903, activeSound, activeSoundHandle, 0, 0);
		}
		if (activeSoundHandle == 0)
			return;
move:
		cS3DVector3 soundPosition(DAT_00b21ba4, DAT_00b21ba4, DAT_00b21ba4);
		GetPosition(soundPosition);
		FUN_00913c9e()->PostEvent(0xca45190f, activeSoundHandle, (int)soundPosition.x, (int)soundPosition.y, (int)soundPosition.z);
	}
}
#pragma code_seg()
