#ifndef SC4_CI206077D2_H
#define SC4_CI206077D2_H

#include "gzcom.h"

class cIGZString;
class cRZString;

// the sound object, interface 0x206077D2; slot 36 is given a song by the radio (0x008D3132)
class cI206077D2 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Play(uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Play(uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual bool IsPlaying() = 0;
	virtual bool Stop() = 0;
	virtual bool Kill() = 0;
	virtual bool StopAllInstances() = 0;
	virtual uint32_t GetUseCount() = 0;
	virtual uint32_t GetID() = 0;
	virtual void SetID(uint32_t state) = 0;
	virtual bool Load() = 0;
	virtual bool Unload() = 0;
	virtual bool IsLoaded() = 0;
	virtual bool Pause(bool) = 0;
	virtual bool Unpause() = 0;
	virtual bool IsPaused() = 0;
	virtual uint32_t GetVolume() = 0;
	virtual bool SetVolume(uint32_t volume) = 0;
	virtual bool FadeVolume(uint32_t, uint32_t, uint32_t, bool) = 0;
	virtual bool IsFading() = 0;
	virtual uint32_t GetPan() = 0;
	virtual bool SetPan(uint32_t pan) = 0;
	virtual uint32_t GetFrequency() = 0;
	virtual bool SetFrequency(uint32_t frequency) = 0;
	virtual uint32_t GetOriginalFrequency() = 0;
	virtual bool SetEffectsType(uint32_t, uint32_t) = 0;
	virtual bool SetEffectsLevel(uint32_t, uint32_t) = 0;
	virtual uint32_t GetSoundPriority() = 0;
	virtual void SetSoundPriority(uint32_t) = 0;
	virtual bool SetName(cIGZString *) = 0;
	virtual bool GetName(uint32_t) = 0;
	virtual bool Unknown35(uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Unknown36(const cRZString *name, uint32_t) = 0;
};

#endif
