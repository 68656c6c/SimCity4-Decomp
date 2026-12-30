// flags: o1
#include "cGZWinGrid.h"

class cIGZGridSound : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0;
	virtual bool Play(cIGZUnknown *sound) = 0;   // slot 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual bool Create(int32_t a, uint32_t iid, cIGZUnknown **outPtr, uint32_t id, uint32_t b, uint32_t c, uint32_t d) = 0;   // slot 13
};
cIGZGridSound *RZGetBtnSound();   // 0x00913C9E

#pragma code_seg()
#pragma code_seg(".text$009A824E")
bool cGZWinGrid::PlaySoundA(int32_t index)
{
	if (soundIDs[index])
	{
		cIGZGridSound *service = RZGetBtnSound();
		if (service)
		{
			cIGZUnknown *sound;
			cIGZGridSound **ps = &service;
			if ((*ps)->Create((sound = 0, 5), 0x5B523BA4, &sound, soundIDs[index], 0, 0, 0))
			{
				if (sound)
				{
					bool result = service->Play(sound);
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
