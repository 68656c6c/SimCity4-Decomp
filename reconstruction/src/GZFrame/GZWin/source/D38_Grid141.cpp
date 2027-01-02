// flags: o1
#include "cGZWinGrid.h"
#include "cIGZSndSys.h"

cIGZSndSys *RZGetBtnSound();   // 0x00913C9E

#pragma code_seg()
#pragma code_seg(".text$009A824E")
bool cGZWinGrid::PlaySoundA(int32_t index)
{
	if (soundIDs[index])
	{
		cIGZSndSys *service = RZGetBtnSound();
		if (service)
		{
			cIGZUnknown *sound;
			cIGZSndSys **ps = &service;
			if ((*ps)->EventCreate((sound = 0, 5), 0x5B523BA4, reinterpret_cast<void **>(&sound), soundIDs[index], 0, 0, 0))
			{
				if (sound)
				{
					bool result = service->DoEvent(reinterpret_cast<cIGZSndEventStd *>(sound));
					if (sound)
						sound->Release();
					return result;
				}
			}
			else if (sound)
				sound->Release();
		}
	}
	return false;
}

#pragma code_seg()
