// flags: o1
// cHitChannel (named after the Mac build; interface 0x206077D2, vtable 0x00AD3FC0,
// constructor 0x0093FE12): a sound object with six interfaces: 0x206077D2
// (primary), 0x306077D2 (+4, 0x00AD3F78), 0x5B34F0AF (+8, 0x00AD3F64), a
// property store 0xFD584467 (+0xC, 0x00AD3F40), 0xAA11A64F (+0x10,
// 0x00AD3F30) and 0x09D002D2 (+0x14, 0x00AD3F1C). Most accessors get or set a
// property by ID through the store, or forward to the player object at +0x24.
// All names are inferred.
#include <list>
#include "cRZAutoRefCount.h"

#include <new>
#include "cHitChannel.h"
#include "gzcom.h"

class cIGZString;
#include "cIPropMap.h"
#include "cISndObject28.h"
#include "cISndPlayer.h"
#include "cSndValue.h"

uint32_t SndPropertyIdFromIndex(uint32_t index);   // 0x009377C9

class cISndPlayerEffect : public cIGZUnknown
{
public:
	virtual bool SetA(float value) = 0;             // +0x0C
	virtual bool SetB(float value) = 0;             // +0x10
	virtual bool SetC(uint32_t value) = 0;          // +0x14
	virtual bool SetD(uint32_t value) = 0;          // +0x18
	virtual bool SetE(float value) = 0;             // +0x1C
};

class cISndPlayerParams : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void SetRolloffFactor(float factor) = 0;          // +0x18
	virtual void GetRolloffFactor(float &factor) = 0;       // +0x1C
};

#pragma code_seg(".text$0093EC35")
bool cHitChannel::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x206077D2)
		*outPtr = static_cast<cI206077D2 *>(this);
	else if (iid == 0x306077D2)
		*outPtr = static_cast<cI306077D2 *>(this);
	else if (iid == 0xFD584467)
		*outPtr = static_cast<cIPropertyStore *>(this);
	else if (iid == 0x5B34F0AF)
		*outPtr = static_cast<cI5B34F0AF *>(this);
	else if (iid == 0xAA11A64F)
		*outPtr = static_cast<cIAA11A64F *>(this);
	else if (iid == 0x09D002D2)
		*outPtr = static_cast<cI09D002D2 *>(this);
	else
		return false;
	AddRef();
	return true;
}

#pragma code_seg(".text$0093ECA6")
uint32_t cHitChannel::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$0093ECC0")
uint32_t cHitChannel::GetPan()
{
	return GetRegisterVal(0xFF3EC880);
}

#pragma code_seg(".text$0093ECCE")
bool cHitChannel::SetPan(uint32_t pan)
{
	return SetRegisterVal(0xFF3EC880, pan, false);
}

#pragma code_seg(".text$0093ECE4")
uint32_t cHitChannel::GetFrequency()
{
	return GetRegisterVal(0xFF099DB2);
}

#pragma code_seg(".text$0093ECF2")
bool cHitChannel::SetFrequency(uint32_t frequency)
{
	return SetRegisterVal(0xFF099DB2, frequency, false);
}

#pragma code_seg(".text$0093ED08")
bool cHitChannel::SetVolume(uint32_t volume)
{
	return SetRegisterVal(0xFF90AAC8, volume, false);
}

#pragma code_seg(".text$0093ED1E")
uint32_t cHitChannel::GetVolume()
{
	return GetRegisterVal(0xFF90AAC8);
}

#pragma code_seg(".text$0093EFE0")
uint32_t cHitChannel::GetValueAB623(uint32_t)
{
	return GetRegisterVal(0xFFAAB623);
}

#pragma code_seg(".text$0093EFF0")
bool cHitChannel::SetValueAB623(float value)
{
	return SetRegisterVal(0xFFAAB623, (uint32_t)value, false);
}

#pragma code_seg(".text$0093F012")
uint32_t cHitChannel::GetValueA6A614(uint32_t)
{
	return GetRegisterVal(0xFFA6A614);
}

#pragma code_seg(".text$0093F022")
bool cHitChannel::SetValueA6A614(float value)
{
	return SetRegisterVal(0xFFA6A614, (uint32_t)value, false);
}

#pragma code_seg(".text$0093F044")
bool cHitChannel::SetFlagCAA344(bool flag)
{
	return SetRegisterVal(0xFFCAA344, flag, false);
}

#pragma code_seg(".text$0093F05C")
bool cHitChannel::GetFlagCAA344()
{
	return GetRegisterVal(0xFFCAA344) ? true : false;
}

#pragma code_seg(".text$0093F06F")
bool cHitChannel::Unload()
{
	if (player)
		player->Pause();
	return true;
}

#pragma code_seg(".text$0093F2F3")
bool cHitChannel::SetObject2C(cIGZUnknown *object, uint32_t)
{
	object2C = object;
	return true;
}

#pragma code_seg(".text$0093F44E")
uint32_t cHitChannel::GetOriginalFrequency()
{
	if (player)
		return player->GetPosition();
	return 0;
}

#pragma code_seg(".text$0093F45D")
uint32_t cHitChannel::GetID()
{
	if (player)
		return player->GetState();
	return 0;
}

#pragma code_seg(".text$0093F46C")
void cHitChannel::SetID(uint32_t state)
{
	if (player)
		player->SetState(state);
}

#pragma code_seg(".text$0093F47B")
void cHitChannel::SetRolloffFactor(float rate)
{
	cISndPlayerParams *params = 0;
	if (player)
	{
		if (player->QueryInterface(0x6B0446EB, (void **)&params))
			params->SetRolloffFactor(rate);
		if (params)
			params->Release();
	}
}

#pragma code_seg(".text$0093F4BA")
void cHitChannel::GetRolloffFactor(float &factor)
{
	cISndPlayerParams *params = 0;
	if (player)
	{
		if (player->QueryInterface(0x6B0446EB, (void **)&params))
			params->GetRolloffFactor(factor);
		if (params)
			params->Release();
	}
}

#pragma code_seg(".text$0093F4F5")
bool cHitChannel::SetInputDryLevel(float value)
{
	cISndPlayerEffect *effect = 0;
	if (player)
	{
		if (player->QueryInterface(0x4B79C1A9, (void **)&effect))
		{
			bool result = effect->SetA(value);
			if (effect)
				effect->Release();
			return result;
		}
		if (effect)
			effect->Release();
	}
	return false;
}

#pragma code_seg(".text$0093F547")
bool cHitChannel::SetInputEffectLevel(float value)
{
	cISndPlayerEffect *effect = 0;
	if (player)
	{
		if (player->QueryInterface(0x4B79C1A9, (void **)&effect))
		{
			bool result = effect->SetB(value);
			if (effect)
				effect->Release();
			return result;
		}
		if (effect)
			effect->Release();
	}
	return false;
}

#pragma code_seg(".text$0093F599")
bool cHitChannel::SetLowPassCutoff(uint32_t value)
{
	cISndPlayerEffect *effect = 0;
	if (player)
	{
		if (player->QueryInterface(0x4B79C1A9, (void **)&effect))
		{
			bool result = effect->SetC(value);
			if (effect)
				effect->Release();
			return result;
		}
		if (effect)
			effect->Release();
	}
	return false;
}

#pragma code_seg(".text$0093F5E7")
bool cHitChannel::SetHighPassCutoff(uint32_t value)
{
	cISndPlayerEffect *effect = 0;
	if (player)
	{
		if (player->QueryInterface(0x4B79C1A9, (void **)&effect))
		{
			bool result = effect->SetD(value);
			if (effect)
				effect->Release();
			return result;
		}
		if (effect)
			effect->Release();
	}
	return false;
}

#pragma code_seg(".text$0093F635")
bool cHitChannel::SetTimeMultiplier(float value)
{
	cISndPlayerEffect *effect = 0;
	if (player)
	{
		if (player->QueryInterface(0x4B79C1A9, (void **)&effect))
		{
			bool result = effect->SetE(value);
			if (effect)
				effect->Release();
			return result;
		}
		if (effect)
			effect->Release();
	}
	return false;
}

#pragma code_seg(".text$0093F933")
cI206077D2 *cHitChannel::AsPrimary()
{
	return this;
}

#pragma code_seg(".text$0093F937")
bool cHitChannel::Init()
{
	refCount = 0;
	return true;
}

#pragma code_seg(".text$0093F93E")
bool cHitChannel::Play(uint32_t, uint32_t, uint32_t)
{
	return NoteOn();
}

#pragma code_seg(".text$0093F949")
bool cHitChannel::Play(uint32_t, uint32_t, uint32_t, uint32_t)
{
	return NoteOn();
}

#pragma code_seg(".text$0093F954")
bool cHitChannel::IsPlaying()
{
	return IsPlayerDone();
}

#pragma code_seg(".text$0093F95C")
bool cHitChannel::Stop()
{
	return Forward42b();
}

#pragma code_seg(".text$0093F964")
bool cHitChannel::Kill()
{
	return StopPlayer();
}

#pragma code_seg(".text$0093F96C")
bool cHitChannel::Pause(bool)
{
	SetRegisterVal(0x18, 1, false);
	return true;
}

#pragma code_seg(".text$0093F97F")
bool cHitChannel::Unpause()
{
	SetRegisterVal(0x18, 0, false);
	return true;
}

#pragma code_seg(".text$0093F990")
bool cHitChannel::IsPaused()
{
	return GetRegisterVal(0x18) != 0;
}

#pragma code_seg(".text$0093FA19")
cISndObj28 *cHitChannel::GetObject28()
{
	return object28->Get10();
}

#pragma code_seg(".text$0093FA21")
bool cHitChannel::Shutdown()
{
	player = 0;
	return true;
}

#pragma code_seg(".text$0093FA2E")
bool cHitChannel::StopPlayer()
{
	if (player)
		player->Stop();
	return true;
}

#pragma code_seg(".text$0093FA3D")
bool cHitChannel::IsPlayerDone()
{
	if (!player)
		return false;
	return player->IsDone();
}

#pragma code_seg(".text$0093FA4C")
bool cHitChannel::IsLoaded()
{
	if (player)
		return player->IsPaused();
	return false;
}

#pragma code_seg(".text$0093F6BA")
uint32_t cHitChannel::GetRegisterVal(uint32_t id)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	cSndUint32Value value;
	std::list<cRZAutoRefCount<cIPropMap> >::iterator end = stores.end();
	for (std::list<cRZAutoRefCount<cIPropMap> >::iterator it = stores.begin(); it != end; ++it)
	{
		if (*it && (*it)->Find(key, value))
			return value.value;
	}
	return 0;
}

#pragma code_seg(".text$0093F71B")
float cHitChannel::GetRegisterFloat(uint32_t id)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	cSndFloatValue value;
	std::list<cRZAutoRefCount<cIPropMap> >::iterator end = stores.end();
	for (std::list<cRZAutoRefCount<cIPropMap> >::iterator it = stores.begin(); it != end; ++it)
	{
		if (*it && (*it)->Find(key, value))
			return value.value;
	}
	return 0.0f;
}

#pragma code_seg(".text$0093F7B4")
bool cHitChannel::HasRegisterVal(uint32_t id)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	return stores.front()->Contains(key);
}

