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

// the primary interface 0x106077D2: slots 3..50. The same interface as cIGZSndSys.h. Names of ours: the class, Svc05, Svc06, Svc07,
// CreateSound, GetListenerInterface, GetFlag3D, GetUnknownC0, GetSoundPath, GetObjectD8, GetObjectD8Ref, GetObjectDC, GetObjectDCRef; the others are original
class cISndService : public cIGZUnknown
{
public:
	virtual cISndListener *GetListenerInterface() = 0;           // +0x0C
	virtual cISndEnvironment *AsIGZSnd3DListenerEx() = 0;     // +0x10
	virtual bool Svc05(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool Svc06(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Svc07(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool DoEvent(cISnd5B523BA4 *event) = 0;                 // +0x20
	virtual bool PostEvent(cISnd5B523BA4 *sound) = 0;          // +0x30
	virtual bool PostEvent(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool PostEvent(uint32_t id, cIGZUnknown *object, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool PostEvent(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool CreateSound(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // +0x34
	virtual bool EventCreate(uint32_t iid, void **out) = 0;     // +0x38
	virtual bool RegisterEventHandler(cISndHandler *handler) = 0;                  // +0x3C
	virtual bool UnregisterEventHandler(cISndHandler *handler) = 0;                  // +0x40
	virtual bool Update(uint32_t tick) = 0;                      // +0x44
	virtual bool GetFlag3D() = 0;                                // +0x48
	virtual void SetDataDirectory(cIGZString const &name) = 0;            // +0x4C
	virtual cIGZString *GetSoundPath() = 0;                      // +0x50
	virtual bool GetEnabledFlag() = 0;                                // +0x54
	virtual void SetEnabledFlag(bool value) = 0;                      // +0x58
	virtual bool SetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t value) = 0;   // +0x5C
	virtual bool GetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t *value) = 0;  // +0x60
	virtual uint32_t GetUnknownC0() = 0;                         // +0x64
	virtual bool GetExtensionDefaultDataSourceClassIdMappingClassId(uint32_t index, uint32_t *out) = 0;  // +0x68
	virtual bool GetExtensionDefaultDataSourceClassIdMappingExtension(uint32_t offset, cIGZString *name) = 0;   // +0x6C
	virtual uint32_t GetMasterVolume() = 0;                            // +0x70
	virtual bool SetMasterVolume(uint32_t unused) = 0;               // +0x74
	virtual bool RegisterTarget(cI5B34F0AF *target, uint32_t priority) = 0;   // +0x78
	virtual bool UnregisterTarget(cI5B34F0AF *target) = 0;          // +0x7C
	virtual bool EnumerateTargets(tObjectCallback callback, uint32_t a, uint32_t b) = 0;   // +0x80
	virtual bool EnableUpdates() = 0;                            // +0x84
	virtual bool DisableUpdates() = 0;                           // +0x88
	virtual bool RegisterRenderer(cISndChild *child) = 0;               // +0x8C
	virtual bool UnregisterRenderer(cISndChild *child) = 0;            // +0x90
	virtual bool IsRegisteredRenderer(cISndChild *child) = 0;               // +0x94
	virtual uint32_t NumRenderers() = 0;                        // +0x98
	virtual bool FindPlayingGZSnd(uint32_t soundId, uint32_t iid, void **out) = 0;   // +0x9C
	virtual bool IsSndPlaying(uint32_t soundId) = 0;                 // +0xA0
	virtual cRZCriticalSection *GetCriticalSection() = 0;                   // +0xA4
	virtual cIGZUnknown *GetObjectD8() = 0;                      // +0xA8
	virtual bool GetObjectD8Ref(cIGZUnknown **out) = 0;          // +0xAC
	virtual cIGZUnknown *GetObjectDC() = 0;                      // +0xB0
	virtual bool GetObjectDCRef(cIGZUnknown **out) = 0;          // +0xB4
	virtual bool AddToMainlineReleaseList(cIGZUnknown *sink) = 0;                 // +0xB8
	virtual void Panic() = 0;                                  // +0xBC
	virtual void SetTestMode(bool value) = 0;                     // +0xC0
	virtual bool GetTestMode() = 0;                               // +0xC4
	virtual uint32_t GetSoundSystemThreadId() = 0;                        // +0xC8
};

#endif
