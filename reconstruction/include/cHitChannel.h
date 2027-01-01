#ifndef SC4_CHITCHANNEL_H
#define SC4_CHITCHANNEL_H
// cHitChannel, from src/o1/cRZDiskRadioStation/SndObject206077D2.cpp
// The class name is the original one (Mac build; vtable 0x00AD3FC0). The names of the members are ours unless a remark says otherwise.

#include <list>
#include "gzcom.h"
#include "cI09D002D2.h"
#include "cI206077D2.h"
#include "cI306077D2.h"
#include "cI5B34F0AF.h"
#include "cIAA11A64F.h"
#include "cIGZString.h"
#include "cIPropMap.h"
#include "cIPropertyStore.h"
#include "cISndObject28.h"
#include "cISndPlayer.h"
#include "cRZAutoRefCount.h"

// Smart pointer that releases a GZCOM interface when it goes out of scope.
// A second copy of the smart pointer: the original calls a different instance
// of cRZAutoRefCount<cIGZUnknown>::operator= for object2C (0x0094909A).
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

class cISndObj28;
class cHitChannel : public cI206077D2, public cI306077D2, public cI5B34F0AF,
	public cIPropertyStore, public cIAA11A64F, public cI09D002D2
{
public:
	bool Prepare();                    // 0x0093F687
	bool CreatePlayer();               // 0x0093F304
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
	virtual bool Unknown36(const cRZString *name, uint32_t);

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

	virtual void Tick(uint32_t);

	virtual bool SetRegisterVal(uint32_t id, uint32_t value, bool quiet);
	virtual uint32_t GetRegisterVal(uint32_t id);
	virtual void ClearRegisterVal(uint32_t id, bool quiet);
	virtual bool HasRegisterVal(uint32_t id);
	virtual bool SetRegisterFloat(uint32_t id, float value, bool quiet);
	virtual float GetRegisterFloat(uint32_t id);

	virtual bool Notify();

	virtual bool SetObject2C(cIGZUnknown *object, uint32_t);
	virtual cISndObj28 *GetObject28();

	bool NotifyChanged(uint32_t id);   // 0x0093FA5B (returns bool here)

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
	cRZAutoRefCount<cIGZUnknown> object30;               // +0x30
	std::list<cRZAutoRefCount<cIPropMap> > stores;      // +0x34
};

#endif
