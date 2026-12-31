#ifndef SC4_CHITTRACKPLAYER_H
#define SC4_CHITTRACKPLAYER_H
// cHitTrackPlayer (named after the Mac build; factory 0x00937855 / constructor 0x0093E8F4,
// object size 0x104): the sound script ("track") interpreter. Eight interfaces:
// the primary 0xBB1BE367 (vtable 0x00AD3E48), the property store 0xFD584467 (+4),
// 0x306077D2 (+8), 0x206077D2 (+0xC), 0xAA11A64F (+0x10), 0x5B34F0AF (+0x14),
// 0xDD583E2D (+0x18, an id set) and 0xE9D00A9A (+0x1C). It embeds a sound object
// (cHitChannel, +0xC8). All interface and member names are inferred.
// Lessons: the original used out-of-line smart pointer copy/assign (cSndRef below);
// the interfaces other than the primary have vtables of their own (the primary is
// novtable); `bool ok = f(); if (!ok)` and early returns with smart pointers change the
// register allocation, so several functions are written in that shape on purpose.
#include <list>
#include <vector>
#include <set>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include <new>
#include "gzcom.h"
#include "cEmbeddedSound.h"
#include "cI09D002D2.h"
#include "cI206077D2.h"
#include "cI306077D2.h"
#include "cI5B34F0AF.h"
#include "cIAA11A64F.h"
#include "cIDD583E2D.h"
#include "cIE9D00A9A.h"
#include "cIGZService3AF85BB7.h"
#include "cIGZServiceBB1BD9A8.h"
#include "cIPersistSeg.h"
#include "cIPropMap.h"
#include "cIPropertyStore.h"
#include "cSndValue.h"
#include "models/RZSysServPtr.h"
class cISndSync;
class cISndIdSource;
class cISndObj28;
class cIResBlock;
class cISndInfoA;
class cIGZMessageTarget;


uint32_t SndPropertyIdFromIndex(uint32_t index);   // 0x009377C9
double SndPow(double x, int n);                    // 0x0093AA7E
cIGZServiceBB1BD9A8 *RZGetServiceBB1BD9A8();       // 0x00913CF6

// A smart pointer with a real copy constructor (the property map slots are copied
// out of the vector with AddRef).
template <class T> class cSndRef
{
public:
	cSndRef() : p(0) {}
	cSndRef(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cSndRef(const cSndRef &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cSndRef()
	{
		if (p)
			p->Release();
	}
	cSndRef &operator=(T *q)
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
	cSndRef &operator=(const cSndRef &o)
	{
		if (&o != this)
			*this = o.p;
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

// the sound service 0x106077D2 (as GetService913C9E in w3_3c1cf59e.cpp)
class cIService913C9E : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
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
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Unused29() = 0;
	virtual bool AddTarget(cI5B34F0AF *target, uint32_t priority) = 0;   // +0x78
	virtual bool RemoveTarget(cI5B34F0AF *target) = 0;                   // +0x7C
};
cIService913C9E *GetService913C9E();  // 0x00913C9E

class cISndInfoB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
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
	virtual uint32_t Get20() = 0;   // +0x50
};

class cISndInfoA : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cISndInfoB *GetInfo() = 0;   // +0x10
};

class cISndIdSource : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual uint32_t GetId() = 0;   // +0x1C
};

class cIResBlock : public cIGZUnknown
{
public:
	virtual uint32_t GetBase() = 0;
};

class cIParentObj : public cIGZUnknown
{
public:
	virtual void Notify(cI206077D2 *child) = 0;
};

// (inferred: an object that is attached to the property store and the sound object)
class cISndSync : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void HandleTimerCallback(cIPropertyStore *store, cIGZUnknown *sound) = 0;   // +0x14
	virtual void Bind(cIPropertyStore *store, cIGZUnknown *sound) = 0;     // +0x18
};

struct cSndLength
{
	uint32_t unknown0;
	uint32_t unknown4;
	uint32_t length;   // +8
};

class cISndObj28 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual uint32_t GetPosition() = 0;   // +0x28
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual cSndLength *GetLength() = 0;   // +0x40
};


// primary interface 0xBB1BE367
class __declspec(novtable) cIGZUnknownNV
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cITrack : public cIGZUnknownNV
{
public:
	virtual cI206077D2 *AsIGZSnd() = 0;                       // 3
	virtual cI306077D2 *AsIGZSnd3D() = 0;                       // 4
	virtual cIDD583E2D *AsIGZSndMultipleSources() = 0;                       // 5
	virtual cIPropertyStore *AsIGZSndRegisterSet() = 0;             // 6
	virtual bool SetTrackDef(cITrackPropMap *) = 0;                                   // 7
	virtual bool GetTrackDef(uint32_t iid, void **out) = 0;       // 8
	virtual bool SetHitList(cIPersistSeg *) = 0;                 // 9
	virtual bool GetHitList(uint32_t iid, void **out) = 0;       // 10
	virtual float CompletionTime() = 0;                                // 11
	virtual bool Reset() = 0;                                   // 12
	virtual bool Update(uint32_t elapsed) = 0;                                   // 13
	virtual bool UpdateArgs(uint32_t, uint32_t, uint32_t, uint32_t) = 0;   // 14
	virtual bool PlayPause() = 0;                                   // 15
	virtual void SetErrorCondition() = 0;                                // 16
	virtual bool GetErrorCondition() = 0;                                // 17
	virtual bool Step() = 0;                                   // 18
	virtual bool CurrentPlayPosition(uint32_t *out) = 0;                      // 19
	virtual ~cITrack() {}                                        // 20
	virtual bool Slot21(uint32_t, uint32_t, uint32_t) = 0;       // 21
	virtual bool Slot22(uint32_t, uint32_t, uint32_t) = 0;       // 22
	virtual uint32_t Slot23() = 0;                               // 23
	virtual bool HandleTimerCallback(uint32_t elapsed) = 0;                   // 24
	virtual bool Slot25(uint32_t, uint32_t) = 0;                 // 25
	virtual bool Slot26(uint32_t) = 0;                           // 26
	virtual bool Slot27(uint32_t, uint32_t) = 0;                 // 27
	virtual bool Slot28() = 0;                                   // 28
	virtual bool SetProperty19(uint32_t) = 0;                    // 29
	virtual bool SetProperty1A(uint32_t) = 0;                    // 30
	virtual bool SetProperty17(uint32_t) = 0;                    // 31
	virtual bool Slot32(uint32_t id) = 0;                                   // 32
	virtual uint32_t Slot33(uint32_t) = 0;                       // 33
};

// (the vector's resize(n), 0x0093E8DC, is not the one in our STLport; it is called by address)
class cRegVector : public std::vector<cSndRef<cITrackPropMap> >
{
public:
	void Resize(uint32_t count);
};

extern int gSndTrackCount;   // 0x00B633B4

class cIGZService106077D2 : public cIService913C9E {};

class cHitTrackPlayer : public cITrack, public cIPropertyStore, public cI306077D2,
	public cI206077D2, public cIAA11A64F, public cI5B34F0AF, public cIDD583E2D,
	public cIE9D00A9A
{
public:
	cHitTrackPlayer();

	// primary
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cI206077D2 *AsIGZSnd();
	virtual cI306077D2 *AsIGZSnd3D();
	virtual cIDD583E2D *AsIGZSndMultipleSources();
	virtual cIPropertyStore *AsIGZSndRegisterSet();
	virtual bool SetTrackDef(cITrackPropMap *);
	virtual bool GetTrackDef(uint32_t iid, void **out);
	virtual bool SetHitList(cIPersistSeg *);
	virtual bool GetHitList(uint32_t iid, void **out);
	virtual float CompletionTime();
	virtual bool Reset();
	virtual bool Update(uint32_t elapsed);
	virtual bool UpdateArgs(uint32_t, uint32_t, uint32_t, uint32_t);
	virtual bool PlayPause();
	virtual void SetErrorCondition();
	virtual bool GetErrorCondition();
	virtual bool Step();
	virtual bool CurrentPlayPosition(uint32_t *out);
	virtual ~cHitTrackPlayer();
	virtual bool Slot21(uint32_t, uint32_t, uint32_t);
	virtual bool Slot22(uint32_t, uint32_t, uint32_t);
	virtual uint32_t Slot23();
	virtual bool HandleTimerCallback(uint32_t elapsed);
	virtual bool Slot25(uint32_t, uint32_t);
	virtual bool Slot26(uint32_t);
	virtual bool Slot27(uint32_t, uint32_t);
	virtual bool Slot28();
	virtual bool SetProperty19(uint32_t);
	virtual bool SetProperty1A(uint32_t);
	virtual bool SetProperty17(uint32_t);
	virtual bool Slot32(uint32_t id);
	virtual uint32_t Slot33(uint32_t);

	// property store
	virtual bool SetProperty(uint32_t id, uint32_t value, bool quiet);
	virtual uint32_t GetProperty(uint32_t id);
	virtual void Set05(uint32_t id, bool quiet);
	virtual bool Get06(uint32_t id);
	virtual bool SetFloatProperty(uint32_t id, float value, bool quiet);
	virtual float GetFloatProperty(uint32_t id);

	// 0x306077D2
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

	// 0x206077D2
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

	// 0xAA11A64F
	virtual bool Notify();
	// 0x5B34F0AF
	virtual void Tick(uint32_t);
	// 0xDD583E2D
	virtual cIdSet GetIds();
	virtual bool AddId(uint32_t id);
	virtual bool RemoveId(uint32_t id);
	virtual bool ClearIds();
	virtual bool Changed();
	// 0xE9D00A9A
	virtual bool SetObject(cIGZUnknown *object);
	virtual bool ClearObject();
	virtual uint32_t Unknown05();

	bool Restart();                                  // 0x0093AE78
	bool PushState();                                // 0x0093AE8C
	void CompareInt(int a, int b);                   // 0x0093A8CB
	void CompareFloat(float a, float b);             // 0x0093A8F9
	bool UpdatePitch();                                  // 0x0093B508
	bool UpdatePatch();                                // 0x0093B9AE
	bool NoteOn(uint32_t);                         // 0x0093BFEF
	int CheckedRegId(int id);                       // 0x0093A7EB
	bool DoCommand();                                // 0x0093C229
	bool StartSndDependent(uint32_t id);                    // 0x0093C0EC

protected:
	cRZString name;                                  // +0x20
	cRZAutoRefCount<cIGZUnknown> p34;                // +0x34
	uint32_t f38;
	uint32_t state;                                  // +0x3C
	uint32_t f40;
	uint32_t f44;
	uint32_t f48;
	uint32_t f4c;                                    // +0x4C
	uint32_t refCount;                               // +0x50
	uint32_t f54;
	bool b58;
	uint32_t f5c;
	uint32_t f60;
	uint32_t f64;
	uint32_t f68;
	uint32_t f6c;
	uint32_t f70;
	uint32_t f74;
	std::list<cIGZMessageTarget *> targets;                // +0x78 (stand-in)
	cRZAutoRefCount<cIPropertyStore> a7c;   // the sound object (QI 0x206077D2 -> a80)
	cRZAutoRefCount<cI206077D2> a80;
	cRZAutoRefCount<cIGZUnknown> a84;
	cRZAutoRefCount<cISndSync> a88;
	cRZAutoRefCount<cIGZServiceBB1BD9A8> a8c;
	cRZAutoRefCount<cIGZUnknown> a90;
	cRZAutoRefCount<cIGZService3AF85BB7> a94;
	std::list<cRZAutoRefCount<cI206077D2> > list98;
	bool cmpEq, cmpGt, cmpLt;                        // +0x9C
	cRegVector regs;                                 // +0xA0
	cSndRef<cIPersistSeg> aac;
	cSndRef<cIPersistSeg> ab0;
	cIdSet ids;                          // +0xB4
	cIGZUnknown *pc0;
	bool bc4;
	cEmbeddedSound embedded;                             // +0xC8: a cHitChannel (w3_snd206077d2.cpp)
	bool b100;
};

#endif
