// flags: o1
// NEAR MISSES (not matching; kept for reference)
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
#include "gzcom.h"
#include "cI206077D2.h"
#include "cI306077D2.h"
#include "cI5B34F0AF.h"
#include "cIAA11A64F.h"
#include "cI09D002D2.h"
#include "cIPropMap.h"
#include "cISndObject28.h"
#include "cISndPlayer.h"

uint32_t SndPropertyIdFromIndex(uint32_t index);   // 0x009377C9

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
	virtual bool IsPaused();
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
	cRZAutoRefCount<cIGZUnknown> object2C;              // +0x2C
	cRZAutoRefCount<cIGZUnknown> object30;              // +0x30
	std::list<cRZAutoRefCount<cIPropMap> > stores;      // +0x34
};

#pragma code_seg(".text$0093F781")
bool cHitChannel::Set05(uint32_t id, uint32_t)
{
	if (id <= 0xFF)
		SndPropertyIdFromIndex(id);
	cIPropMap *m = stores.front();
	return m->Remove(id);
}

#pragma code_seg()
