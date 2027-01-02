#ifndef SC4_CRZRADIO_H
#define SC4_CRZRADIO_H
// cRZRadio, from src/o1/cRZRadio/RZRadio122.cpp

#include <vector>
#include "gzcom.h"
#include "cI206077D2.h"
#include "cIGZRadio.h"
#include "cIGZRadioStation.h"
#include "cIGZString.h"
#include "cISndHandler.h"
#include "cISndService.h"
#include "cRZString.h"
#include "cRZSystemService.h"

class cIGZService0054B7D5;
class cLangMgr;

class cRZRadio : public cRZSystemService, public cIGZRadio, public cISndHandler
{
public:
	cRZRadio();
	virtual ~cRZRadio();

	// cIGZUnknown (all three bases)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cIGZSystemService / cIGZRadio (shared)
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t totalTickFrames);

	// new virtuals (primary vtable, slots 13-19)
	virtual void SetField64(cIGZService0054B7D5 *v);
	virtual void SetSoundSystem(cISndService *server) { messages = server; }
	virtual bool IsFading();
	virtual bool SetupDiskStations();
	virtual bool DoesAtLeastOneSoundEntryExistForTheGivenDirectory(const cRZString &dir);
	virtual bool GetLanguageDirectoryName(uint32_t lang, cRZString *out);
	virtual void FinalRelease();

	// cIGZRadio
	virtual bool OnIdle();
	virtual cI206077D2 *GetRadioSound() { return sound; }
	virtual bool PlaySong(const cIGZString &song);
	virtual void PlayNextSong(bool toggle);
	virtual bool GetCurrentStation(uint32_t &id);
	virtual bool GetCurrentStation(char *name);
	virtual cIGZRadioStation *GetStation(uint32_t id);
	virtual bool SetStation(uint32_t id);
	virtual cIGZRadioStation *GetStation(const char *name);
	virtual bool SetStation(const char *name, void *fade);
	virtual int32_t GetVolume() { return volume; }
	virtual bool SetVolume(uint32_t volume);
	virtual int32_t GetStationCount();
	virtual bool IsStationAvailable(const char *name);
	virtual bool AddStation(cIGZRadioStation *station);
	virtual bool RemoveStation(cIGZRadioStation *station, bool release);
	virtual bool RemoveStation(const char *name, bool release);
	virtual bool RemoveAllStations(bool release);
	virtual bool TurnOn(bool toggle);
	virtual bool IsOn();
	virtual void Mute(bool toggle);
	virtual bool GetOption(int32_t option);
	virtual void SetOption(bool value, int32_t option);
	virtual bool GetRadioDirectory(cIGZString &path);
	virtual cIGZString &SetRadioDirectory(const cIGZString &path);
	virtual void SetOnDemandState(bool state) { b70 = state; }
	virtual void StopPlayback();
	virtual bool GetCurrentSong(cRZString &song);
	virtual void SetCurrentSong(const cRZString &song);
	virtual bool IsPlaying();
	virtual void ReadSettings(void *settings);
	virtual void WriteSettings(void *settings);

	// cISndHandler
	virtual bool DoEvent(cISnd5B523BA4 *event);

	void NotifyStop();                 // 0x008D2C20
	void NotifyPlayNext(bool toggle);  // 0x008D2C39
	void NotifyVolume(uint32_t volume);     // 0x008D2C5F
	void NotifyChanged();              // 0x008D2C7D
	void NotifyStation(uint32_t a, uint32_t b);  // 0x008D2BFF
	void ApplyVolume(const cRZString *song);   // 0x008D3132
	void SendPlayMessage(const cRZString &song);   // 0x008D3BF8

protected:
	bool initialized;                  // +0x24
	uint32_t refs;                          // +0x28
	uint32_t f2c;                           // +0x2C
	std::vector<cIGZRadioStation *> stations;   // +0x30
	uint32_t volume;                        // +0x3C
	uint32_t muteCount;                     // +0x40
	bool on;                           // +0x44
	uint32_t current;                       // +0x48
	bool opt0, opt1, opt2;             // +0x4C..+0x4E
	cRZString directory;               // +0x50
	cLangMgr *languageManager;        // +0x64, slot 15 is called
	cISndService *messages;              // +0x68: slot 7 posts, slot 16 removes a handler
	cI206077D2 *sound;                // +0x6C
	bool b70, b71;                     // +0x70, +0x71
	cRZString f74;                     // +0x74
	bool playing;                      // +0x88
	bool b89;                          // +0x89
	uint32_t savedVolume;                   // +0x8C
};

#endif
