#ifndef SC4_CIBDD9D7A5VOICE_H
#define SC4_CIBDD9D7A5VOICE_H

#include "gzcom.h"

class cIBDD9D7A5Voice : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Play(int32_t volume, bool once, bool start) = 0;                     // +0x18
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual int32_t GetState() = 0;                                                   // +0x50
	virtual bool SetVolume(int32_t volume) = 0;                                       // +0x54
	virtual void PlayLooped(int32_t a, int32_t volume, int32_t loops, bool start) = 0;   // +0x58
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual int32_t GetFrequency() = 0;                                               // +0x68
	virtual void SetFrequency(int32_t frequency) = 0;                                 // +0x6C
};

#endif
