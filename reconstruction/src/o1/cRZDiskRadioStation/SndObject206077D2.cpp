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
// A second copy of the smart pointer: the original calls a different instance
// of cRZAutoRefCount<cIGZUnknown>::operator= here (0x0094909A).

// Smart pointer that releases a GZCOM interface when it goes out of scope.
template <class T> class cRZAutoRefCountL
{
public:
	cRZAutoRefCountL() : p(0) {}
	cRZAutoRefCountL(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCountL()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCountL &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	// for QueryInterface(): releases the current object first
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}

	T *p;
};

#include <new>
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

class cIPropertyStore : public cIGZUnknown
{
public:
	virtual bool SetProperty(uint32_t id, uint32_t value, bool quiet) = 0;
	virtual uint32_t GetProperty(uint32_t id) = 0;
	virtual bool Set05(uint32_t id, uint32_t value) = 0;
	virtual bool Get06(uint32_t id) = 0;
	virtual bool SetFloatProperty(uint32_t id, float value, bool quiet) = 0;
	virtual float GetFloatProperty(uint32_t id) = 0;
};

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
	virtual uint32_t IsPaused() = 0;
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
	virtual bool Unknown36(uint32_t, uint32_t) = 0;
};

class cI306077D2 : public cIGZUnknown
{
public:
	virtual cI206077D2 *AsPrimary() = 0;
	virtual void GetPosition(float *x, float *y, float *z) = 0;
	virtual bool SetPosition(float x, float y, float z) = 0;
	virtual void Pos06(float *x, float *y, float *z) = 0;
	virtual bool Pos07(float x, float y, float z) = 0;
	virtual void Pos08(float *ax, float *ay, float *az, float *bx, float *by, float *bz) = 0;
	virtual bool Pos09(float ax, float ay, float az, float bx, float by, float bz) = 0;
	virtual void Pos10(uint32_t) = 0;
	virtual uint32_t GetValueAB623(uint32_t) = 0;
	virtual bool SetValueAB623(float value) = 0;
	virtual uint32_t GetValueA6A614(uint32_t) = 0;
	virtual bool SetValueA6A614(float value) = 0;
	virtual bool SetFlagCAA344(bool flag) = 0;
	virtual bool GetFlagCAA344() = 0;
};

class cI5B34F0AF : public cIGZUnknown
{
public:
	virtual void Unknown03(uint32_t) = 0;
};

class cIAA11A64F : public cIGZUnknown
{
public:
	virtual void Unknown03() = 0;
};

class cI09D002D2 : public cIGZUnknown
{
public:
	virtual bool SetObject2C(cIGZUnknown *object, uint32_t) = 0;
	virtual uint32_t GetObject28Value() = 0;
};

class cHitChannel : public cI206077D2, public cI306077D2, public cI5B34F0AF,
	public cIPropertyStore, public cIAA11A64F, public cI09D002D2
{
public:
	cHitChannel();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();
	virtual bool Play(uint32_t, uint32_t, uint32_t);
	virtual bool Play(uint32_t, uint32_t, uint32_t, uint32_t);
	virtual bool IsPlaying();
	virtual bool Stop();
	virtual bool Kill();
	virtual bool StopAllInstances();
	virtual uint32_t GetUseCount();
	virtual uint32_t GetID();
	virtual void SetID(uint32_t state);
	virtual bool Load();
	virtual bool Unload();
	virtual bool IsLoaded();
	virtual bool Pause(bool);
	virtual bool Unpause();
	virtual uint32_t IsPaused();
	virtual uint32_t GetVolume();
	virtual bool SetVolume(uint32_t volume);
	virtual bool FadeVolume(uint32_t, uint32_t, uint32_t, bool);
	virtual bool IsFading();
	virtual uint32_t GetPan();
	virtual bool SetPan(uint32_t pan);
	virtual uint32_t GetFrequency();
	virtual bool SetFrequency(uint32_t frequency);
	virtual uint32_t GetOriginalFrequency();
	virtual bool SetEffectsType(uint32_t, uint32_t);
	virtual bool SetEffectsLevel(uint32_t, uint32_t);
	virtual uint32_t GetSoundPriority();
	virtual void SetSoundPriority(uint32_t);
	virtual bool SetName(cIGZString *);
	virtual bool GetName(uint32_t);
	virtual bool Unknown35(uint32_t, uint32_t, uint32_t);
	virtual bool Unknown36(uint32_t, uint32_t);

	virtual cI206077D2 *AsPrimary();
	virtual void GetPosition(float *x, float *y, float *z);
	virtual bool SetPosition(float x, float y, float z);
	virtual void Pos06(float *x, float *y, float *z);
	virtual bool Pos07(float x, float y, float z);
	virtual void Pos08(float *ax, float *ay, float *az, float *bx, float *by, float *bz);
	virtual bool Pos09(float ax, float ay, float az, float bx, float by, float bz);
	virtual void Pos10(uint32_t);
	virtual uint32_t GetValueAB623(uint32_t);
	virtual bool SetValueAB623(float value);
	virtual uint32_t GetValueA6A614(uint32_t);
	virtual bool SetValueA6A614(float value);
	virtual bool SetFlagCAA344(bool flag);
	virtual bool GetFlagCAA344();

	virtual void Unknown03(uint32_t);

	virtual bool SetProperty(uint32_t id, uint32_t value, bool quiet);
	virtual uint32_t GetProperty(uint32_t id);
	virtual bool Set05(uint32_t id, uint32_t value);
	virtual bool Get06(uint32_t id);
	virtual bool SetFloatProperty(uint32_t id, float value, bool quiet);
	virtual float GetFloatProperty(uint32_t id);

	virtual void Unknown03();

	virtual bool SetObject2C(cIGZUnknown *object, uint32_t);
	virtual uint32_t GetObject28Value();

	void NotifyChanged(uint32_t id);   // 0x0093FA5B

	// introduced here (primary slots 37-53)
	virtual ~cHitChannel();
	virtual bool Unknown38();
	virtual bool Unknown39();
	virtual bool NoteOn();
	virtual bool Forward42b();
	virtual bool StopPlayer();
	virtual bool IsPlayerDone();
	virtual bool UpdatePitch();
	virtual bool UpdateVolPan();
	virtual bool CopyAllRegisters(uint32_t *, uint32_t);
	virtual void SetRolloffFactor(float rate);
	virtual void GetRolloffFactor(float &factor);
	virtual bool SetInputDryLevel(float value);
	virtual bool SetInputEffectLevel(float value);
	virtual bool SetLowPassCutoff(uint32_t value);
	virtual bool SetHighPassCutoff(uint32_t value);
	virtual bool SetTimeMultiplier(float value);

protected:
	int32_t refCount;                                   // +0x18
	uint32_t value1C;                                   // +0x1C
	bool flag20;                                        // +0x20
	cRZAutoRefCount<cISndPlayer> player;                // +0x24
	cRZAutoRefCount<cISndObject28> object28;            // +0x28
	cRZAutoRefCountL<cIGZUnknown> object2C;              // +0x2C
	cRZAutoRefCountL<cIGZUnknown> object30;              // +0x30
	std::list<cRZAutoRefCount<cIPropMap> > stores;      // +0x34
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
	return GetProperty(0xFF3EC880);
}

#pragma code_seg(".text$0093ECCE")
bool cHitChannel::SetPan(uint32_t pan)
{
	return SetProperty(0xFF3EC880, pan, false);
}

#pragma code_seg(".text$0093ECE4")
uint32_t cHitChannel::GetFrequency()
{
	return GetProperty(0xFF099DB2);
}

#pragma code_seg(".text$0093ECF2")
bool cHitChannel::SetFrequency(uint32_t frequency)
{
	return SetProperty(0xFF099DB2, frequency, false);
}

#pragma code_seg(".text$0093ED08")
bool cHitChannel::SetVolume(uint32_t volume)
{
	return SetProperty(0xFF90AAC8, volume, false);
}

#pragma code_seg(".text$0093ED1E")
uint32_t cHitChannel::GetVolume()
{
	return GetProperty(0xFF90AAC8);
}

#pragma code_seg(".text$0093EFE0")
uint32_t cHitChannel::GetValueAB623(uint32_t)
{
	return GetProperty(0xFFAAB623);
}

#pragma code_seg(".text$0093EFF0")
bool cHitChannel::SetValueAB623(float value)
{
	return SetProperty(0xFFAAB623, (uint32_t)value, false);
}

#pragma code_seg(".text$0093F012")
uint32_t cHitChannel::GetValueA6A614(uint32_t)
{
	return GetProperty(0xFFA6A614);
}

#pragma code_seg(".text$0093F022")
bool cHitChannel::SetValueA6A614(float value)
{
	return SetProperty(0xFFA6A614, (uint32_t)value, false);
}

#pragma code_seg(".text$0093F044")
bool cHitChannel::SetFlagCAA344(bool flag)
{
	return SetProperty(0xFFCAA344, flag, false);
}

#pragma code_seg(".text$0093F05C")
bool cHitChannel::GetFlagCAA344()
{
	return GetProperty(0xFFCAA344) ? true : false;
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
	SetProperty(0x18, 1, false);
	return true;
}

#pragma code_seg(".text$0093F97F")
bool cHitChannel::Unpause()
{
	SetProperty(0x18, 0, false);
	return true;
}

#pragma code_seg(".text$0093F990")
uint32_t cHitChannel::IsPaused()
{
	return GetProperty(0x18) != 0;
}

#pragma code_seg(".text$0093FA19")
uint32_t cHitChannel::GetObject28Value()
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
uint32_t cHitChannel::GetProperty(uint32_t id)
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
float cHitChannel::GetFloatProperty(uint32_t id)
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
bool cHitChannel::Get06(uint32_t id)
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

