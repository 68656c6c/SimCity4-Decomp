// flags: o1
// cHitTrackPlayer_0093C229::DoCommand (0x0093C229): executes one instruction of a sound track script.
// The opcode at ip selects one of 97 cases (jump table 0x0093DC8B). Class model as in SndTrack.cpp;
// interface and slot names are inferred.
#include <list>
#include <vector>
#include <set>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include <new>
#include "gzcom.h"
#include "models/RZSysServPtr.h"
#include "cEmbeddedSound.h"
#include "cI206077D2.h"
#include "cI306077D2.h"
#include "cI5B34F0AF.h"
#include "cIAA11A64F.h"
#include "cIDD583E2D.h"
#include "cIE9D00A9A.h"
#include "cIGZService3AF85BB7.h"
#include "cIPersistSeg.h"
#include "cIPropertyStore.h"
#include "cISndService.h"
class cIGZServiceBB1BD9A8_0093C229;
class cISndSync_0093C229;
class cIResBlock_0093C229;
class cISndInfoA_0093C229;

// (as in w3_sndvalue.cpp)
class cSndValue_0093C229
{
public:
	virtual ~cSndValue_0093C229() {}
	virtual bool CopyFrom_0093C229(const cSndValue_0093C229 *other) = 0;
	virtual bool Assign(const cSndValue_0093C229 &other) = 0;
	virtual cSndValue_0093C229 *CloneInto_0093C229(void *buffer) const = 0;
	virtual uint32_t GetType() const = 0;
	virtual uint32_t GetSize_0093C229() const = 0;
	virtual uint32_t GetDataSize_0093C229() const = 0;
	virtual int Compare(const cSndValue_0093C229 &other) const = 0;
	virtual int Compare2_0093C229(const cSndValue_0093C229 &other) const = 0;
};

template <class T, uint32_t kType> class tSndValue_0093C229 : public cSndValue_0093C229
{
public:
	tSndValue_0093C229() : value(0) {}
	tSndValue_0093C229(T v) : value(v) {}
	virtual bool CopyFrom_0093C229(const cSndValue_0093C229 *other)
	{
		if (other && other->GetType() == GetType())
		{
			value = static_cast<const tSndValue_0093C229 *>(other)->value;
			return true;
		}
		return false;
	}
	virtual bool Assign(const cSndValue_0093C229 &other)
	{
		if (other.GetType() == GetType())
		{
			value = static_cast<const tSndValue_0093C229 &>(other).value;
			return true;
		}
		return false;
	}
	virtual cSndValue_0093C229 *CloneInto_0093C229(void *buffer) const
	{
		if (buffer)
			new (buffer) tSndValue_0093C229(*this);
		return (cSndValue_0093C229 *)buffer;
	}
	virtual uint32_t GetType() const { return kType; }
	virtual uint32_t GetSize_0093C229() const { return sizeof(*this); }
	virtual uint32_t GetDataSize_0093C229() const { return GetSize_0093C229() - 4; }
	virtual int Compare(const cSndValue_0093C229 &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_0093C229 &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}
	virtual int Compare2_0093C229(const cSndValue_0093C229 &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_0093C229 &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}

	T value;
};

typedef tSndValue_0093C229<uint32_t, 0xEB61E4F7> cSndUint32Value_0093C229;

cIGZServiceBB1BD9A8_0093C229 *RZGetServiceBB1BD9A8_0093C229();       // 0x00913CF6

// A smart pointer with a real copy constructor (the property map slots are copied
// out of the vector with AddRef).
template <class T> class cSndRef_0093C229
{
public:
	cSndRef_0093C229() : p(0) {}
	cSndRef_0093C229(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cSndRef_0093C229(const cSndRef_0093C229 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cSndRef_0093C229()
	{
		if (p)
			p->Release();
	}
	cSndRef_0093C229 &operator=(T *q)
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
	cSndRef_0093C229 &operator=(const cSndRef_0093C229 &o)
	{
		if (&o != this)
			*this = o.p;
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	void **AsPPVoid();   // 0x00874DA3
	T *p;
};

// a property map (as in w3_snd206077d2.cpp)
class cIPropMap_0093C229 : public cIGZUnknown
{
public:
	virtual bool Insert(const uint32_t &key, const cSndValue_0093C229 &value) = 0;     // +0x0C
	virtual bool Remove(const uint32_t &key) = 0;                             // +0x10
	virtual void Clear() = 0;                                                // +0x14
	virtual bool First(uint32_t *key, cSndUint32Value_0093C229 **entry) = 0;           // +0x18
	virtual bool Next_0093C229(uint32_t *key, cSndUint32Value_0093C229 **entry) = 0;            // +0x1C
	virtual bool Find(const uint32_t &key, cSndValue_0093C229 &value) = 0;             // +0x20
	virtual bool Contains(const uint32_t &key) = 0;                           // +0x24
};

class cISndSync_0093C229;

// the service with the log call at +0x74 (as in w2_services.cpp)
class cIGZServiceBB1BD9A8_0093C229 : public cIGZUnknown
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
	virtual bool GetResource_0093C229(uint32_t id, cIResBlock_0093C229 **outObject, uint32_t *outOffset) = 0;   // +0x34
	virtual const unsigned char *ResolveLabel(uint32_t id) = 0;   // +0x38
	virtual void Unused15() = 0;
	virtual bool CreateInto(uint32_t id, uint32_t iid, void **out) = 0;   // +0x40
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual cISndSync_0093C229 *GetSync_0093C229(uint32_t id) = 0;   // +0x58
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual int Random(int low, int high) = 0;   // +0x68
	virtual void Unknown27(int a, int b) = 0;   // +0x6C
	virtual void Unused28() = 0;
	virtual void Log_0093C229(void *source, const char *message) = 0;   // +0x74
	virtual void Unused30() = 0;
	virtual void Unused31() = 0;
	virtual bool Method32(uint32_t object, uint32_t parameter, uint32_t *result) = 0;   // +0x80
	virtual void Unused33() = 0;
	virtual void Unused34() = 0;
	virtual cISndInfoA_0093C229 *Lookup(uint32_t id) = 0;   // +0x8C
	virtual void Unused36() = 0;
	virtual void Method37(uint32_t id, cI206077D2 *object) = 0;   // +0x94
	virtual bool Method38(uint32_t id, cI206077D2 **object) = 0;   // +0x98
	virtual void Slot39(cI206077D2 *object, uint32_t) = 0;   // +0x9C
};

class cISndInfoB_0093C229 : public cIGZUnknown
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
	virtual uint32_t Get20_0093C229() = 0;   // +0x50
};

class cISndInfoA_0093C229 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cISndInfoB_0093C229 *GetInfo_0093C229() = 0;   // +0x10
};

class cIResBlock_0093C229 : public cIGZUnknown
{
public:
	virtual uint32_t GetBase_0093C229() = 0;
};

// (inferred: an object that is attached to the property store and the sound object)
class cISndSync_0093C229 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void HandleTimerCallback_0093C229(cIPropertyStore *store, cIGZUnknown *sound) = 0;   // +0x14
	virtual void Bind_0093C229(cIPropertyStore *store, cIGZUnknown *sound) = 0;     // +0x18
};


class cSndValue_0093C229;
class cIGZServiceBB1BD9A8_0093C229;
class cISndSync_0093C229;

// The original's set<uint32_t> here is a different copy of the template from
typedef std::set<uint32_t, cIdLess> cIdSet_0093C229;


class cITrack_0093C229 : public cIGZUnknown
{
public:
	virtual cI206077D2 *AsIGZSnd_0093C229() = 0;                       // 3
	virtual cI306077D2 *AsIGZSnd3D_0093C229() = 0;                       // 4
	virtual cIDD583E2D *AsIGZSndMultipleSources_0093C229() = 0;                       // 5
	virtual cIPropertyStore *AsIGZSndRegisterSet() = 0;             // 6
	virtual bool SetTrackDef(cIPropMap_0093C229 *) = 0;                                   // 7
	virtual bool GetTrackDef_0093C229(uint32_t iid, void **out) = 0;       // 8
	virtual bool SetHitList_0093C229(cIPersistSeg *) = 0;                 // 9
	virtual bool GetHitList_0093C229(uint32_t iid, void **out) = 0;       // 10
	virtual float CompletionTime_0093C229() = 0;                                // 11
	virtual bool Reset() = 0;                                   // 12
	virtual bool Update(uint32_t elapsed) = 0;                                   // 13
	virtual bool UpdateArgs(uint32_t, uint32_t, uint32_t, uint32_t) = 0;   // 14
	virtual bool PlayPause() = 0;                                   // 15
	virtual void SetErrorCondition_0093C229() = 0;                                // 16
	virtual bool GetErrorCondition_0093C229() = 0;                                // 17
	virtual bool Step() = 0;                                   // 18
	virtual bool CurrentPlayPosition(uint32_t *out) = 0;                      // 19
	virtual ~cITrack_0093C229() {}                                        // 20
	virtual bool Slot21(uint32_t, uint32_t, uint32_t) = 0;       // 21
	virtual bool Slot22(uint32_t, uint32_t, uint32_t) = 0;       // 22
	virtual uint32_t Slot23() = 0;                               // 23
	virtual bool HandleTimerCallback_0093C229(uint32_t elapsed) = 0;                   // 24
	virtual bool Slot25(uint32_t, uint32_t) = 0;                 // 25
	virtual bool SetTrackDataEntryPoint_0093C229(uint32_t) = 0;           // 26
	virtual bool Slot27(uint32_t, uint32_t) = 0;                 // 27
	virtual bool Slot28() = 0;                                   // 28
	virtual bool SetProperty19_0093C229(uint32_t) = 0;                    // 29
	virtual bool SetProperty1A_0093C229(uint32_t) = 0;                    // 30
	virtual bool SetProperty17_0093C229(uint32_t) = 0;                    // 31
	virtual bool Slot32(uint32_t id) = 0;                                   // 32
	virtual uint32_t Slot33(uint32_t) = 0;                       // 33
};

// (the vector's resize(n), 0x0093E8DC, is not the one in our STLport; it is called by address)
class cRegVector_0093C229 : public std::vector<cSndRef_0093C229<cIPropMap_0093C229> >
{
public:
	void Resize(uint32_t count);
};

// (inferred: the property cache the track scripts read and write globals through)
class cIGlobalCache_0093C229 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual bool Slot6(uint32_t a, uint32_t b, uint32_t c) = 0;   // +0x18
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual bool SetGlobal(uint32_t id, uint32_t value) = 0;      // +0x2C
	virtual void Unused12() = 0;
	virtual bool GetGlobal(uint32_t id, cSndValue_0093C229 *value) = 0;    // +0x34
};
typedef bool (*cTrackFilter)(cIGZUnknown *, uint32_t);

bool SndStopIfId_0093C229(cIGZUnknown *object, uint32_t id, uint32_t);   // 0x0093AB4B
bool SndRestartIfId_0093C229(cIGZUnknown *object, uint32_t id, uint32_t);   // 0x0093ABD4

class cHitTrackPlayer_0093C229 : public cITrack_0093C229, public cIPropertyStore, public cI306077D2,
	public cI206077D2, public cIAA11A64F, public cI5B34F0AF, public cIDD583E2D,
	public cIE9D00A9A
{
public:
	cHitTrackPlayer_0093C229();

	// primary
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cI206077D2 *AsIGZSnd_0093C229();
	virtual cI306077D2 *AsIGZSnd3D_0093C229();
	virtual cIDD583E2D *AsIGZSndMultipleSources_0093C229();
	virtual cIPropertyStore *AsIGZSndRegisterSet();
	virtual bool SetTrackDef(cIPropMap_0093C229 *);
	virtual bool GetTrackDef_0093C229(uint32_t iid, void **out);
	virtual bool SetHitList_0093C229(cIPersistSeg *);
	virtual bool GetHitList_0093C229(uint32_t iid, void **out);
	virtual float CompletionTime_0093C229();
	virtual bool Reset();
	virtual bool Update(uint32_t elapsed);
	virtual bool UpdateArgs(uint32_t, uint32_t, uint32_t, uint32_t);
	virtual bool PlayPause();
	virtual void SetErrorCondition_0093C229();
	virtual bool GetErrorCondition_0093C229();
	virtual bool Step();
	virtual bool CurrentPlayPosition(uint32_t *out);
	virtual ~cHitTrackPlayer_0093C229();
	virtual bool Slot21(uint32_t, uint32_t, uint32_t);
	virtual bool Slot22(uint32_t, uint32_t, uint32_t);
	virtual uint32_t Slot23();
	virtual bool HandleTimerCallback_0093C229(uint32_t elapsed);
	virtual bool Slot25(uint32_t, uint32_t);
	virtual bool SetTrackDataEntryPoint_0093C229(uint32_t);
	virtual bool Slot27(uint32_t, uint32_t);
	virtual bool Slot28();
	virtual bool SetProperty19_0093C229(uint32_t);
	virtual bool SetProperty1A_0093C229(uint32_t);
	virtual bool SetProperty17_0093C229(uint32_t);
	virtual bool Slot32(uint32_t id);
	virtual uint32_t Slot33(uint32_t);

	// property store
	virtual bool SetRegisterVal(uint32_t id, uint32_t value, bool quiet);
	virtual uint32_t GetRegisterVal(uint32_t id);
	virtual void ClearRegisterVal(uint32_t id, bool quiet);
	virtual bool HasRegisterVal(uint32_t id);
	virtual bool SetRegisterFloat(uint32_t id, float value, bool quiet);
	virtual float GetRegisterFloat(uint32_t id);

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
	virtual bool SetPan(uint32_t pitch);
	virtual uint32_t GetFrequency();
	virtual bool SetFrequency(uint32_t pan);
	virtual uint32_t GetOriginalFrequency();
	virtual bool SetEffectsType(uint32_t, uint32_t);
	virtual bool SetEffectsLevel(uint32_t, uint32_t);
	virtual uint32_t GetSoundPriority();
	virtual void SetSoundPriority(uint32_t);
	virtual bool SetName(cIGZString *);
	virtual bool GetName(uint32_t);
	virtual bool Unknown35(uint32_t, uint32_t, uint32_t);
	virtual bool Unknown36(const cRZString *name, uint32_t);

	// 0xAA11A64F
	virtual bool Notify();
	// 0x5B34F0AF
	virtual void Tick(uint32_t);
	// 0xDD583E2D
	virtual cIdSet GetIds();
	virtual bool AddId(uint32_t id);
	virtual bool RemoveSource(uint32_t id);
	virtual bool ClearIds();
	virtual bool Changed();
	// 0xE9D00A9A
	virtual bool SetObject(cIGZUnknown *object);
	virtual bool ClearObject();
	virtual uint32_t Unknown05();

	bool Restart_0093C229();                                  // 0x0093AE78
	bool PushState_0093C229();                                // 0x0093AE8C
	void CompareInt_0093C229(int a, int b);                   // 0x0093A8CB
	void CompareFloat_0093C229(float a, float b);             // 0x0093A8F9
	bool SyncPan_0093C229();                                  // 0x0093B508
	bool UpdatePatch_0093C229();                                // 0x0093B9AE
	int CheckedRegId_0093C229(int id);                       // 0x0093A7EB
	bool NoteOn_0093C229(uint32_t id);                     // 0x0093BFEF (name inferred)
	bool DoCommand();                                // 0x0093C229
	bool StartSndDependent_0093C229(uint32_t id);                    // 0x0093C0EC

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
	const unsigned char *scriptCode;                       // +0x68 (start of the script)
	const unsigned char *ip;                         // +0x6C
	uint32_t f70;
	const unsigned char *savedIp;                    // +0x74
	std::list<const unsigned char *> retStack;       // +0x78 (return addresses)
	cRZAutoRefCount<cIPropertyStore> a7c;   // the sound object (QI 0x206077D2 -> a80)
	cRZAutoRefCount<cI206077D2> a80;
	cRZAutoRefCount<cIPropertyStore> a84;
	cRZAutoRefCount<cISndSync_0093C229> a88;
	cRZAutoRefCount<cIGZServiceBB1BD9A8_0093C229> a8c;
	cRZAutoRefCount<cIGZUnknown> a90;
	cRZAutoRefCount<cIGZService3AF85BB7> a94;
	std::list<cRZAutoRefCount<cI206077D2> > list98;
	bool cmpEq, cmpGt, cmpLt;                        // +0x9C
	cRegVector_0093C229 regs;                                 // +0xA0
	cSndRef_0093C229<cIPersistSeg> aac;
	cSndRef_0093C229<cIPersistSeg> ab0;
	cIdSet_0093C229 ids;                          // +0xB4
	cIGZUnknown *pc0;
	bool bc4;
	cEmbeddedSound embedded;                             // +0xC8: a cHitChannel (w3_snd206077d2.cpp)
	bool b100;
};

#define TRK_LOG_0093C229(msg) RZGetServiceBB1BD9A8_0093C229()->Log_0093C229(this, msg)
// reads one register operand; an id above 0x7F is a script error
#define TRK_REG_0093C229(var, msg) int var = CheckedRegId_0093C229(*ip++); if (var > 0x7F) { TRK_LOG_0093C229(msg); break; }

// Executes the instruction at ip (opcodes 1..97). Returns true, except that a finished note
// (case 3) returns the sound object's own result. The jump instructions test the compare flags
// (cmpEq / cmpGt / cmpLt) set by the Test, TextX and Cmp instructions. Script errors are logged.
#pragma code_seg(".text$0093C229")
bool cHitTrackPlayer_0093C229::DoCommand()
{
	const unsigned char *start = ip;
	switch (*ip++)
	{
	case 88:
		TRK_LOG_0093C229("Track threw an exception (throw instruction)");
		// fall through
	case 91:
	{
		int a = CheckedRegId_0093C229(*ip++);
		int b = CheckedRegId_0093C229(*ip++);
		uint32_t value = GetRegisterVal(b);
		a7c->SetRegisterVal(a, value, false);
		break;
	}
	case 92:
		a80->Play(GetRegisterVal(0xFF141C48), GetRegisterVal(0xFF9250B3), GetRegisterVal(0xFF9EC945), GetRegisterVal(0xFF1885BE));
		break;
	case 83:
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8_0093C229, 0xBB1BD9A8, 0x1B2CE671> service;
		uint32_t value = GetRegisterVal(0xFFAE9DDB);
		service->Slot39(static_cast<cI206077D2 *>(this), value);
		break;
	}
	case 84:
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8_0093C229, 0xBB1BD9A8, 0x1B2CE671> service;
		service->Slot39(static_cast<cI206077D2 *>(this), 0);
		break;
	}
	case 1:
	{
		int a = CheckedRegId_0093C229(*ip++);
		uint32_t patch = GetRegisterVal(a);
		int b = CheckedRegId_0093C229(*ip++);
		f48 = GetRegisterVal(b);
		if (!NoteOn_0093C229(patch))
		{
			GetRegisterVal(0xFFAEC905);
			TRK_LOG_0093C229("Could not set patch - file or resource not found");
		}
		break;
	}
	case 2:
		NoteOn_0093C229(*ip++);
		break;
	case 3:
		ip++;
		if (a80)
			return a80->Stop();
		break;
	case 4:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdLoadb");
		if (!SetRegisterVal(r, *ip++, false))
			TRK_LOG_0093C229("Could not set register at kTrackCmdLoadb");
		break;
	}
	case 5:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdLoadl");
		uint32_t value = *(const uint32_t *)ip;
		ip += 4;
		if (!SetRegisterVal(r, value, false))
			TRK_LOG_0093C229("Could not set register at kTrackCmdLoadl");
		break;
	}
	case 96:
	{
		uint32_t dest = *(const uint32_t *)ip;
		ip += 4;
		uint32_t src = *(const uint32_t *)ip;
		ip += 4;
		uint32_t value = GetRegisterVal(src);
		if (!SetRegisterVal(dest, value, false))
			TRK_LOG_0093C229("Could not set local property at kTrackCmdSetDirect");
		break;
	}
	case 97:
	{
		uint32_t dest = *(const uint32_t *)ip;
		ip += 4;
		uint32_t src = *(const uint32_t *)ip;
		ip += 4;
		uint32_t id = GetRegisterVal(src);
		uint32_t value = GetRegisterVal(id);
		if (!SetRegisterVal(dest, value, false))
			TRK_LOG_0093C229("Could not set local property at kTrackCmdSetIndirect");
		break;
	}
	case 6:
	case 74:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSet Dest");
		TRK_REG_0093C229(src, "TRACK ERROR: kTrackCmdSet Src");
		uint32_t value = GetRegisterVal(src);
		if (!SetRegisterVal(dest, value, false))
			TRK_LOG_0093C229("Could not set local property at kTrackCmdSet");
		break;
	}
	case 75:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSetLocalTarget Dest");
		TRK_REG_0093C229(src, "TRACK ERROR: kTrackCmdSetLocalTarget Src");
		uint32_t value = GetRegisterVal(src);
		if (a84 && !a84->SetRegisterVal(dest, value, false))
			TRK_LOG_0093C229("Could not set register at kTrackCmdSetLocalTarget");
		break;
	}
	case 76:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSetTargetLocal Dest");
		TRK_REG_0093C229(src, "TRACK ERROR: kTrackCmdSetTargetLocal Src");
		uint32_t value = GetRegisterVal(src);
		if (!SetRegisterVal(dest, value, false))
			TRK_LOG_0093C229("Could not set local property at kTrackCmdSetTargetLocal");
		break;
	}
	case 86:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdSetLocalGlobal Dest");
		uint32_t key = GetRegisterVal(a);
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdSetLocalGlobal Src");
		uint32_t value = GetRegisterVal(b);
		cRZSysServPtrGame<cISndService, 0x106077D2, 0x23CECBA0> service;
		cRZAutoRefCount<cIGlobalCache_0093C229> cache;
		if (!service->GetObjectD8Ref(reinterpret_cast<cIGZUnknown **>(&cache.p)))
			TRK_LOG_0093C229("Could not get global property cache at kTrackCmdSetLocalGlobal");
		else if (!cache->SetGlobal(key, value))
			TRK_LOG_0093C229("Could not set global property at kTrackCmdSetLocalGlobal");
		break;
	}
	case 87:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSetLocalGlobal Dest");
		uint32_t id = *(const uint32_t *)ip;
		ip += 4;
		cRZSysServPtrGame<cISndService, 0x106077D2, 0x23CECBA0> service;
		cRZAutoRefCount<cIGlobalCache_0093C229> cache;
		cSndUint32Value_0093C229 value;
		if (!service->GetObjectD8Ref(reinterpret_cast<cIGZUnknown **>(&cache.p)))
			TRK_LOG_0093C229("Could not get global property cache at kTrackCmdSetGlobalLocal");
		else if (!cache->GetGlobal(id, &value))
			TRK_LOG_0093C229("Could not get global property at kTrackCmdSetGlobalLocal");
		if (!SetRegisterVal(dest, value.value, false))
			TRK_LOG_0093C229("Could not set local property at kTrackCmdSetGlobalLocal");
		break;
	}
	case 47:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdInc Dest");
		uint32_t value = GetRegisterVal(r) + 1;
		SetRegisterVal(r, value, false);
		break;
	}
	case 48:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdDec Dest");
		uint32_t value = GetRegisterVal(r) - 1;
		SetRegisterVal(r, value, false);
		break;
	}
	case 13:
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8_0093C229, 0xBB1BD9A8, 0x1B2CE671> service;
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		ip = scriptCode + offset;
		break;
	}
	case 7:
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8_0093C229, 0xBB1BD9A8, 0x1B2CE671> service;
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		retStack.push_front(ip);
		ip = scriptCode + offset;
		break;
	}
	case 10:
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8_0093C229, 0xBB1BD9A8, 0x1B2CE671> service;
		uint32_t label = *(const uint32_t *)ip;
		ip += 4;
		retStack.push_front(ip);
		ip = service->ResolveLabel(label);
		break;
	}
	case 8:
		if (!retStack.empty())
		{
			const unsigned char *target = retStack.front();
			retStack.pop_front();
			ip = target;
		}
		else if (b58)
		{
			b58 = false;
			Release();
		}
		break;
	case 12:
		if (b58)
		{
			b58 = false;
			Release();
		}
		break;
	case 9:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdWait");
		f44 = GetRegisterVal(r);
		break;
	}
	case 11:
		if (a7c && a80->IsPlaying())
		{
			ip--;
			f44 = 2;
		}
		break;
	case 77:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitEq Src");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitEq Dest");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (av != bv)
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 78:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitNe Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitNe Src");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (av == bv)
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 79:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitGt Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitGt lDestRegNum");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (!(av > bv))
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 80:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitLt Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitLt lDestRegNum");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (!(av < bv))
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 81:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitGe Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitGe lDestRegNum");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (!(av >= bv))
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 82:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdWaitLe Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdWaitLe lDestRegNum");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		if (!(av <= bv))
		{
			ip -= 3;
			f44 = 2;
		}
		break;
	}
	case 14:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdTest");
		CompareInt_0093C229(GetRegisterVal(r), 0);
		break;
	}
	case 85:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdTextX Dest");
		TRK_REG_0093C229(lowReg, "TRACK ERROR: kTrackCmdTextX Min");
		int highReg = CheckedRegId_0093C229(*ip++);
		int value = GetRegisterVal(dest);
		int low = GetRegisterVal(lowReg);
		int high = GetRegisterVal(highReg);
		cmpGt = value < high;
		cmpLt = value > low;
		cmpEq = (value < low || value > high) ? 1 : 0;
		break;
	}
	case 20:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdCmp Dest");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdCmp Src");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		CompareInt_0093C229(av, bv);
		break;
	}
	case 62:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 63:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (!cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 64:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (cmpGt && !cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 65:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (cmpLt && !cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 66:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (cmpGt || cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 67:
	{
		uint32_t offset = *(const uint32_t *)ip;
		ip += 4;
		if (cmpLt || cmpEq)
			ip = scriptCode + offset;
		break;
	}
	case 16:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdAdd lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdAdd lSrcReg");
		int value = GetRegisterVal(a);
		value += GetRegisterVal(b);
		SetRegisterVal(a, value, false);
		break;
	}
	case 17:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdSub lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdSub lSrcReg");
		int value = GetRegisterVal(a);
		value -= GetRegisterVal(b);
		SetRegisterVal(a, value, false);
		break;
	}
	case 18:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdDiv lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdDiv lSrcReg");
		int value = GetRegisterVal(a);
		value /= static_cast<int>(GetRegisterVal(b));
		SetRegisterVal(a, value, false);
		break;
	}
	case 19:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdMul lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdMul lSrcReg");
		int value = GetRegisterVal(a);
		value *= GetRegisterVal(b);
		SetRegisterVal(a, value, false);
		break;
	}
	case 21:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdLess lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdLess lSrcReg");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		int result = av < bv;
		SetRegisterVal(a, result, false);
		break;
	}
	case 22:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdGreater lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdGreater lSrcReg");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		int result = av > bv;
		SetRegisterVal(a, result, false);
		break;
	}
	case 40:
	{
		// (the original computes a > b here, the same as Greater)
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdAnd lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdAnd lSrcReg");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		int result = av > bv;
		SetRegisterVal(a, result, false);
		break;
	}
	case 41:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdNand lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdNand lSrcReg");
		int result = !(GetRegisterVal(a) && GetRegisterVal(b));
		SetRegisterVal(a, result, false);
		break;
	}
	case 42:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdOr lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdOr lSrcReg");
		int value = GetRegisterVal(a);
		value |= GetRegisterVal(b);
		SetRegisterVal(a, value, false);
		break;
	}
	case 43:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdNor lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdNor lSrcReg");
		int result = !(GetRegisterVal(a) || GetRegisterVal(b));
		SetRegisterVal(a, result, false);
		break;
	}
	case 44:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdXor lDestReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdXor lSrcReg");
		int value = GetRegisterVal(a);
		value ^= GetRegisterVal(b);
		SetRegisterVal(a, value, false);
		break;
	}
	case 23:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdNot lDestReg");
		int result = !GetRegisterVal(a);
		SetRegisterVal(a, result, false);
		break;
	}
	case 24:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdRand lDestReg");
		TRK_REG_0093C229(lowReg, "TRACK ERROR: kTrackCmdRand lMinReg");
		TRK_REG_0093C229(highReg, "TRACK ERROR: kTrackCmdRand lMaxReg");
		int low = GetRegisterVal(lowReg);
		int high = GetRegisterVal(highReg);
		int value = RZGetServiceBB1BD9A8_0093C229()->Random(high, low);
		SetRegisterVal(a, value, false);
		break;
	}
	case 25:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdRand lDestReg");
		int value = GetRegisterVal(a);
		if (value < 0)
			value = -value;
		SetRegisterVal(a, value, false);
		break;
	}
	case 45:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdMax lDestReg");
		int limit = *(const int *)ip;
		ip += 4;
		int value = GetRegisterVal(a);
		if (value > limit)
			SetRegisterVal(a, limit, false);
		break;
	}
	case 46:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdMin lDestReg");
		int limit = *(const int *)ip;
		ip += 4;
		int value = GetRegisterVal(a);
		if (value < limit)
			SetRegisterVal(a, limit, false);
		break;
	}
	case 28:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdAssert lDestReg");
		if (GetRegisterVal(a) == 0)
			Stop();
		break;
	}
	case 27:
		Stop();
		break;
	case 31:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdGetVar lMaxReg");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdGetVar lSrcReg");
		uint32_t id = GetRegisterVal(b);
		uint32_t value = GetRegisterVal(id);
		SetRegisterVal(a, value, false);
		break;
	}
	case 32:
		ip = savedIp;
		break;
	case 33:
		savedIp = ip;
		break;
	case 34:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdCallback lRegId1");
		TRK_REG_0093C229(b, "TRACK ERROR: kTrackCmdCallback lRegId2");
		int av = GetRegisterVal(a);
		int bv = GetRegisterVal(b);
		RZGetServiceBB1BD9A8_0093C229()->Unknown27(av, bv);
		break;
	}
	case 68:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSmartSetList lSrcReg");
		uint32_t id = GetRegisterVal(r);
		if (id)
			a8c->CreateInto(id, 0xDB1ACFB2, ab0.AsPPVoid());
		else
			ab0 = aac;
		if (!ab0)
			TRK_LOG_0093C229("Undefined Hit List");
		break;
	}
	case 69:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSeqGroupKill Src");
		uint32_t id = GetRegisterVal(r);
		cI206077D2 *object = 0;
		RZGetServiceBB1BD9A8_0093C229()->Method38(id, &object);
		if (object && object != AsIGZSnd_0093C229())
		{
			if (object->IsPlaying())
			{
				cITrack_0093C229 *track = 0;
				object->QueryInterface(0xBB1BE367, (void **)&track);
				cIPropertyStore *other = track->AsIGZSndRegisterSet();
				if (!other->GetRegisterVal(0xFF53DBF3))
					object->Kill();
				else if (other->GetRegisterVal(0xFF0AD592) && other->GetRegisterVal(0xFF47F685) == 0xFF53DBF3)
				{
					ip = start;
					f44 = 2;
				}
				else
				{
					other->SetRegisterVal(0xFFD1C82F, 0xC350, false);
					other->SetRegisterVal(0xFF47F685, 0xFF53DBF3, false);
					other->SetRegisterVal(0xFF0AD592, 1, false);
					ip = start;
					f44 = 2;
				}
			}
			else
				RZGetServiceBB1BD9A8_0093C229()->Method37(id, AsIGZSnd_0093C229());
		}
		else
			RZGetServiceBB1BD9A8_0093C229()->Method37(id, AsIGZSnd_0093C229());
		break;
	}
	case 70:
	case 71:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSeqGroupReturn lSrcReg");
		uint32_t id = GetRegisterVal(r);
		if (id == 0)
		{
			TRK_LOG_0093C229("kTrackCmdSeqGroupKill: No group ID");
			break;
		}
		cI206077D2 *object;
		RZGetServiceBB1BD9A8_0093C229()->Method38(id, &object);
		if (object && object != AsIGZSnd_0093C229())
		{
			if (object->IsPlaying())
				Kill();
		}
		else
			RZGetServiceBB1BD9A8_0093C229()->Method37(id, AsIGZSnd_0093C229());
		break;
	}
	case 73:
	{
		TRK_REG_0093C229(src, "TRACK ERROR: kTrackCmdSeqGroupTrackId lSrcReg");
		int dest = CheckedRegId_0093C229(*ip++);
		uint32_t id = GetRegisterVal(src);
		if (id == 0)
		{
			TRK_LOG_0093C229("Illegal sequence group ID");
			break;
		}
		uint32_t state = 0;
		cI206077D2 *object;
		if (RZGetServiceBB1BD9A8_0093C229()->Method38(id, &object) && object)
			state = object->GetID();
		SetRegisterVal(dest, state, false);
		break;
	}
	case 35:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSmartAdd lSrcReg");
		uint32_t value = GetRegisterVal(r);
		ab0->Add(value);
		break;
	}
	case 36:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSmartRemove lSrcReg");
		uint32_t value = GetRegisterVal(r);
		ab0->Remove(value);
		break;
	}
	case 37:
		ab0->Clear();
		break;
	case 38:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdSmartSetCrit lSrcReg");
		uint32_t value = GetRegisterVal(r);
		ab0->SetCriterion(value);
		break;
	}
	case 39:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSmartChoose Dest");
		if (!ab0)
		{
			TRK_LOG_0093C229("HitList is NULL");
			break;
		}
		if (!ab0->GetCount())
		{
			TRK_LOG_0093C229("Attempt to choose from empty hitlist");
			break;
		}
		uint32_t value = ab0->Choose();
		SetRegisterVal(dest, value, false);
		break;
	}
	case 95:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdSmartIndex Dest");
		TRK_REG_0093C229(src, "TRACK ERROR: kTrackCmdSmartIndex Src");
		if (!ab0)
		{
			TRK_LOG_0093C229("HitList is NULL");
			break;
		}
		if (!ab0->GetCount())
		{
			TRK_LOG_0093C229("Attempt to index empty hitlist");
			break;
		}
		int index = GetRegisterVal(src);
		if (index >= (int)ab0->GetCount())
			index = ab0->GetCount() - 1;
		uint32_t value;
		ab0->GetAt(index, &value);
		SetRegisterVal(dest, value, false);
		break;
	}
	case 49:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdPrintReg lSrcReg");
		GetRegisterVal(r);
		break;
	}
	case 50:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdPlayTrack Src");
		uint32_t id = GetRegisterVal(r);
		if (id == 0)
		{
			TRK_LOG_0093C229("Attempt to playtrack 0");
			break;
		}
		StartSndDependent_0093C229(id);
		break;
	}
	case 51:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdKillTrack Src");
		uint32_t id = GetRegisterVal(r);
		if (id)
		{
			cRZSysServPtrGame<cISndService, 0x106077D2, 0x23CECBA0> service;
			service->EnumerateTargets(SndStopIfId_0093C229, id, 0);
		}
		else
			Kill();
		break;
	}
	case 90:
	{
		TRK_REG_0093C229(r, "TRACK ERROR: kTrackCmdKillTrack Src");
		uint32_t id = GetRegisterVal(r);
		if (id == 0)
			break;
		cRZSysServPtrGame<cISndService, 0x106077D2, 0x23CECBA0> service;
		service->EnumerateTargets(SndRestartIfId_0093C229, id, 0);
		break;
	}
	case 72:
	{
		TRK_REG_0093C229(dest, "TRACK ERROR: kTrackCmdKillTrack Dest");
		CheckedRegId_0093C229(*ip++);
		TRK_REG_0093C229(parm, "TRACK ERROR: kTrackCmdKillTrack Parm");
		uint32_t object = GetRegisterVal(0xFFB4335C);
		if (!object)
		{
			TRK_LOG_0093C229("App data request has no game object id\n");
			break;
		}
		uint32_t parameter = GetRegisterVal(parm);
		uint32_t result;
		if (!RZGetServiceBB1BD9A8_0093C229()->Method32(object, parameter, &result))
		{
			TRK_LOG_0093C229("Illegal source parameter request");
			break;
		}
		SetRegisterVal(dest, result, false);
		break;
	}
	case 89:
	{
		TRK_REG_0093C229(a, "TRACK ERROR: kTrackCmdKillTrack Dest");
		uint32_t av = GetRegisterVal(a);
		CheckedRegId_0093C229(*ip++);
		uint32_t object = GetRegisterVal(0xFFB4335C);
		if (!object)
		{
			TRK_LOG_0093C229("App data request has no game object id\n");
			break;
		}
		TRK_REG_0093C229(c, "TRACK ERROR: kTrackCmdKillTrack Parm");
		uint32_t cv = GetRegisterVal(c);
		cRZSysServPtrGame<cISndService, 0x106077D2, 0x23CECBA0> service;
		cRZAutoRefCount<cIGlobalCache_0093C229> cache;
		if (!service->GetObjectD8Ref(reinterpret_cast<cIGZUnknown **>(&cache.p)))
			TRK_LOG_0093C229("Could not get global property cache");
		else if (!cache->Slot6(object, cv, av))
			TRK_LOG_0093C229("Could not set global property");
		break;
	}
	case 15:
	case 29:
	case 30:
	case 93:
	case 94:
		break;
	default:
		TRK_LOG_0093C229("Illegal Instruction");
		break;
	}
	return true;
}
#pragma code_seg()
