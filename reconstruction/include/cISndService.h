#ifndef SC4_CISNDSERVICE_H
#define SC4_CISNDSERVICE_H

#include "gzcom.h"

class cI5B34F0AF;
class cIGZString;
class cISnd5B523BA4;
class cISndChild;
class cISndEnvironment;
class cISndHandler;
class cISndListener;
class cRZCriticalSection;

typedef bool (*tObjectCallback)(cIGZUnknown *, uint32_t, uint32_t);

// the primary interface 0x106077D2: slots 3..50. The same interface as cIGZSndSys.h, with names of ours
class cISndService : public cIGZUnknown
{
public:
	virtual cISndListener *GetListenerInterface() = 0;           // +0x0C
	virtual cISndEnvironment *GetEnvironmentInterface() = 0;     // +0x10
	virtual bool Svc05(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool Svc06(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Svc07(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Dispatch(cISnd5B523BA4 *event) = 0;                 // +0x20
	virtual bool Svc09(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool Svc10(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Svc11(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool SubmitSound(cISnd5B523BA4 *sound) = 0;          // +0x30
	virtual bool CreateSound(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // +0x34
	virtual bool CreateSound2(uint32_t iid, void **out) = 0;     // +0x38
	virtual bool AddHandler(cISndHandler *handler) = 0;                  // +0x3C
	virtual bool RemoveHandler(cISndHandler *handler) = 0;                  // +0x40
	virtual bool Update(uint32_t tick) = 0;                      // +0x44
	virtual bool GetFlag3D() = 0;                                // +0x48
	virtual void SetName(cIGZString const &name) = 0;            // +0x4C
	virtual cIGZString *GetSoundPath() = 0;                      // +0x50
	virtual bool GetFlag3C() = 0;                                // +0x54
	virtual void SetFlag3C(bool value) = 0;                      // +0x58
	virtual bool SetConfig(cIGZString const &name, uint32_t value) = 0;   // +0x5C
	virtual bool GetConfig(cIGZString const &name, uint32_t *value) = 0;  // +0x60
	virtual uint32_t GetUnknownC0() = 0;                         // +0x64
	virtual bool GetSection(uint32_t index, uint32_t *out) = 0;  // +0x68
	virtual bool NextConfigName(uint32_t offset, cIGZString *name) = 0;   // +0x6C
	virtual uint32_t GetVolume() = 0;                            // +0x70
	virtual bool ApplyVolume(uint32_t unused) = 0;               // +0x74
	virtual bool AddTarget(cI5B34F0AF *target, uint32_t priority) = 0;   // +0x78
	virtual bool RemoveTarget(cI5B34F0AF *target) = 0;          // +0x7C
	virtual bool ForEachTarget(tObjectCallback callback, uint32_t a, uint32_t b) = 0;   // +0x80
	virtual bool EnableForward() = 0;                            // +0x84
	virtual bool DisableForward() = 0;                           // +0x88
	virtual bool AddChild(cISndChild *child) = 0;               // +0x8C
	virtual bool RemoveChild(cISndChild *child) = 0;            // +0x90
	virtual bool HasChild(cISndChild *child) = 0;               // +0x94
	virtual uint32_t GetChildCount() = 0;                        // +0x98
	virtual bool QuerySound(uint32_t soundId, uint32_t iid, void **out) = 0;   // +0x9C
	virtual bool HasSound(uint32_t soundId) = 0;                 // +0xA0
	virtual cRZCriticalSection *GetLock() = 0;                   // +0xA4
	virtual cIGZUnknown *GetObjectD8() = 0;                      // +0xA8
	virtual bool GetObjectD8Ref(cIGZUnknown **out) = 0;          // +0xAC
	virtual cIGZUnknown *GetObjectDC() = 0;                      // +0xB0
	virtual bool GetObjectDCRef(cIGZUnknown **out) = 0;          // +0xB4
	virtual bool AddSink(cIGZUnknown *sink) = 0;                 // +0xB8
	virtual void StopAll() = 0;                                  // +0xBC
	virtual void SetFlag121(bool value) = 0;                     // +0xC0
	virtual bool GetFlag121() = 0;                               // +0xC4
	virtual uint32_t GetFaderState() = 0;                        // +0xC8
};

#endif
