#ifndef SC4_CGZSNDSYS_H
#define SC4_CGZSNDSYS_H
// cGZSndSys, from src/o1/cSndSystem/SndSystem.cpp
// The class name is the original one (Mac build; vtable 0x00AD7180). The names of the virtual functions are original too, except these, which are ours:
// Svc05, Svc06, Svc07, CreateSound, GetListenerInterface, GetFlag3D, SetFlag3D, GetUnknownC0, GetSoundPath, GetObjectD8, GetObjectD8Ref, GetObjectDC,
// GetObjectDCRef, Mixer03, Mixer04. The data members have names of ours. The class ID is 0xE41CE9FD.

#include <list>
#include <map>
#include "gzcom.h"
#include "cI206077D2.h"
#include "cI5B34F0AF.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZScheduler.h"
#include "cIGZString.h"
#include "cIGZSystemService.h"
#include "cISndChild.h"
#include "cISndEnvironment.h"
#include "cISndHandler.h"
#include "cISndListener.h"
#include "cISndMaster.h"
#include "cISndMixer.h"
#include "cISndService.h"
#include "cISnd5B523BA4.h"
#include "cRZCallbackTimer.h"
#include "cRZCriticalSection.h"
#include "cRZMessage2Standard.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cSndRef.h"

// a child backend implementing 0x406077D2 (listener)
class cISnd406077D2 : public cIGZUnknown
{
public:
	virtual bool Unused03() = 0;
	virtual bool Unused04() = 0;
	virtual void CommitDeferredSettings() = 0;
	virtual bool Unused06() = 0;
	virtual bool SetPosition(float x, float y, float z) = 0;                           // +0x1C
	virtual bool Unused08() = 0;
	virtual bool SetOrientation(float a, float b, float c, float d, float e, float f) = 0;   // +0x24
	virtual bool Unused10() = 0;
};

// a child implementing 0x5B30E7B3 (environment)
class cISnd5B30E7B3 : public cIGZUnknown
{
public:
	virtual bool Unused03() = 0;
	virtual bool SetVelocity(float x, float y, float z) = 0;   // +0x10
	virtual bool Unused05() = 0;
	virtual bool Unused06() = 0;
	virtual bool Unused07() = 0;
	virtual bool SetDopplerFactor(float v) = 0;   // +0x20
	virtual bool Unused09() = 0;
	virtual bool SetRolloffFactor(float v) = 0;   // +0x28
	virtual bool Unused11() = 0;
	virtual bool SetDistanceFactor(float v) = 0;   // +0x30
};

// the sound event (0x38 bytes; constructors 0x0096BA6D and 0x0096BB0E, both call 0x009134D6 of the base; allocator
// 0x0096BAD1). Its original name is cGZSndEventStd (vtables 0x00AD75A0 and, at +0x2C, 0x00AD7580)
class cSndObj : public cRZMessage2Standard, public cISnd5B523BA4
{
public:
	cSndObj();
	cSndObj(uint32_t id, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	static void *operator new(size_t size);
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool HasId();
	virtual uint32_t GetId();
	virtual void SetId(uint32_t id);
	virtual cISndParams *GetParams();

	uint32_t id;    // +0x30
	bool hasId;     // +0x34
};

// the configuration table (a cRZIniFileSections): lower-case names to values
struct tSections : public std::map<cRZString, uint32_t>
{
	~tSections();                            // 0x00662B30
	void *find(const cRZString &name);       // 0x00662840 (the node, or the header)
	uint32_t &Index(const cRZString &name);   // 0x006638F0
};

typedef std::list<cRefA<cISndChild> > tChildList;

typedef std::list<cRefA<cI5B34F0AF> > tTargetList;

typedef std::list<cRefB<cISndHandler> > tHandlerList;

typedef std::list<cRefB<cIGZUnknown> > tSinkList;

// a smart pointer member that releases its object when the owner dies
template <class T, int K> struct cMemberRef
{
	cMemberRef() : p(0) {}
	void Assign(T *q);   // 0x0094909A
	void **AsPPVoid();   // K 1: 0x004F20A0, K 2: 0x00874DA3
	~cMemberRef()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

// the service 0xE0203660 (its slot 7 gives a name)
class cIServiceE0203660 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual const char *GetName() = 0;   // +0x1C
};

class cGZSndSys : public cISndService, public cIGZSystemService, public cIGZMessageTarget2,
	public cISndListener, public cISndEnvironment, public cISndMixer
{
public:
	cGZSndSys();                                   // 0x00968773
	virtual ~cGZSndSys();                          // slot 51 (body 0x009681FA)
	virtual void SetFlag3D(bool value);             // slot 52

	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cISndListener *GetListenerInterface();
	virtual cISndEnvironment *AsIGZSnd3DListenerEx();
	virtual void SetDataDirectory(cIGZString const &name);
	virtual bool GetFlag3D();
	virtual bool GetEnabledFlag();
	virtual void SetEnabledFlag(bool value);
	virtual uint32_t GetUnknownC0();
	virtual uint32_t GetMasterVolume();
	virtual bool EnableUpdates();
	virtual bool DisableUpdates();
	virtual cRZCriticalSection *GetCriticalSection();
	virtual bool FindPlayingGZSnd(uint32_t soundId, uint32_t iid, void **out);
	virtual bool DoMessage(cIGZMessage2 *message);
	virtual bool PostEvent(cISnd5B523BA4 *sound);
	virtual bool Svc05(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool Svc06(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool Svc07(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool PostEvent(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool PostEvent(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool PostEvent(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool DoEvent(cISnd5B523BA4 *event);
	virtual bool CreateSound(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool EventCreate(uint32_t iid, void **out);
	virtual bool IsSndPlaying(uint32_t soundId);
	virtual bool EnumerateTargets(tObjectCallback callback, uint32_t a, uint32_t b);
	virtual bool UnregisterRenderer(cISndChild *child);
	virtual bool IsRegisteredRenderer(cISndChild *child);
	virtual uint32_t NumRenderers();
	virtual bool RegisterRenderer(cISndChild *child);
	virtual bool RegisterEventHandler(cISndHandler *handler);
	virtual bool UnregisterEventHandler(cISndHandler *handler);
	virtual bool RegisterTarget(cI5B34F0AF *target, uint32_t priority);
	virtual bool UnregisterTarget(cI5B34F0AF *target);
	virtual bool AddToMainlineReleaseList(cIGZUnknown *sink);
	virtual void Panic();
	virtual bool Update(uint32_t tick);
	virtual bool SetMasterVolume(uint32_t unused);
	virtual bool GetExtensionDefaultDataSourceClassIdMappingClassId(uint32_t index, uint32_t *out);
	virtual bool SetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t value);
	virtual bool GetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t *value);
	virtual bool GetExtensionDefaultDataSourceClassIdMappingExtension(uint32_t offset, cIGZString *name);
	bool DoMessageInternal();
	bool CallEach(tObjectCallback callback, uint32_t a, uint32_t b);   // 0x00967885
	virtual cIGZUnknown *GetObjectD8();
	virtual bool GetObjectD8Ref(cIGZUnknown **out);
	virtual cIGZUnknown *GetObjectDC();
	virtual bool GetObjectDCRef(cIGZUnknown **out);
	virtual void SetTestMode(bool value);
	virtual bool GetTestMode();
	virtual uint32_t GetSoundSystemThreadId();
	virtual cIGZString *GetSoundPath();

	// cIGZSystemService
	virtual uint32_t GetServiceID();            // 0x009DB800 (shared)
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();       // 0x00875293 (shared)
	virtual bool IsServiceRunning();            // 0x00949ADE (shared)
	virtual void SetServiceRunning(bool running);   // 0x00949B73 (shared)
	virtual bool Init();                        // 0x00967FE4
	virtual bool Shutdown();                    // 0x009683EF
	virtual bool OnTick(uint32_t totalTickFrames);   // 0x0093878E (shared)
	virtual bool OnIdle(uint32_t totalIdleFrames);   // 0x0091559A (shared)
	virtual int32_t GetServiceTickPriority();   // 0x00875293 (shared)

	// cISndListener
	virtual bool SetPosition(float x, float y, float z);
	virtual bool SetOrientation(float a, float b, float c, float d, float e, float f);
	virtual void GetPosition(float *x, float *y, float *z);
	virtual void GetOrientation(float *a, float *b, float *c, float *d, float *e, float *f);

	virtual void CommitDeferredSettings();
	// cISndMixer
	virtual bool Mixer03(uint32_t a, float b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Mixer04(uint32_t a, float b);

	// cISndEnvironment
	virtual bool SetVelocity(float x, float y, float z);
	virtual bool SetAll(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11);
	virtual bool SetDopplerFactor(float v);
	virtual bool SetRolloffFactor(float v);
	virtual bool SetDistanceFactor(float v);
	virtual void GetVelocity(float *x, float *y, float *z);
	virtual void GetAll(float *a0, float *a1, float *a2, float *a3, float *a4, float *a5,
		float *a6, float *a7, float *a8, float *a9, float *a10, float *a11);
	virtual void GetDopplerFactor(float *v);
	virtual void GetRolloffFactor(float *v);
	virtual void GetDistanceFactor(float *v);

protected:
	bool hasName;                  // +0x18
	cRZString name;                // +0x1C
	cMemberRef<cISndMaster, 0> master;   // +0x30
	uint32_t refCount;             // +0x34
	uint32_t serviceId;            // +0x38
	bool flag3C;                   // +0x3C
	bool flag3D;                   // +0x3D
	cRZTimer timer;                // +0x40
	cRZTimer *unk58;               // +0x58
	cRZCallbackTimer *fader;             // +0x5C
	cRZCriticalSection lock60;     // +0x60
	bool forward;                  // +0x68
	tTargetList soundsA;            // +0x6C
	tTargetList soundsB;            // +0x70
	tTargetList pendingAddA;        // +0x74
	tTargetList pendingAddB;        // +0x78
	tTargetList pendingRemove;      // +0x7C
	long soundsBusy;               // +0x80
	long pendingBusy;              // +0x84
	cRZCriticalSection lock88;     // +0x88
	tChildList children;           // +0x90
	long childrenBusy;             // +0x94
	cRZCriticalSection lock98;     // +0x98
	tHandlerList listA0;             // +0xA0
	tHandlerList listA4;             // +0xA4
	tHandlerList listA8;             // +0xA8
	long busyAC;                   // +0xAC
	long busyB0;                   // +0xB0
	cRZCriticalSection lockB4;     // +0xB4
	tSections sections;            // +0xBC (cRZIniFileSections)
	tSinkList sinks;              // +0xC8
	long sinksBusy;                // +0xCC
	cRZCriticalSection lockD0;     // +0xD0
	cMemberRef<cIGZUnknown, 1> objectD8;   // +0xD8
	cMemberRef<cIGZUnknown, 2> objectDC;   // +0xDC
	uint32_t volume;               // +0xE0
	float listenerPos[3];          // +0xE4
	float listenerOri[6];          // +0xF0
	float velocity[3];             // +0x108
	float valueA;                  // +0x114
	float valueB;                  // +0x118
	float valueC;                  // +0x11C
	bool shuttingDown;             // +0x120
	bool flag121;                  // +0x121
};

#endif
