// flags: o1
// cRZRadio (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService (+0, cRZUnknown at +4), cIGZRadio (+0x1C, vtable 0x00ACC310),
// cIGZMessageTarget (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZMessage.h"
#include "cRZUnknown.h"
#include "cIGZMessageTarget.h"
#include "cIGZRadioStation.h"
#include "cRZSystemService.h"

struct sStr78;

struct sStr78   // a string temporary whose destructor is the plain one
{
	uint32_t vp;
	std::string s;
	uint32_t rc;
	sStr78(const std::string &src);   // 0x00408B90
};

// a radio station (cRZDiskRadioStation): slots 0-2 cIGZUnknown, then
class cIGZRadio;

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB {};
template <class B, int N> struct FillOn : FillOn<B, N - 1> { virtual void f(IdxB<B, N>) = 0; };
template <class B> struct FillOn<B, 0> : B { };
class cSnd0 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5() = 0;
	virtual void Play(uint32_t volume, uint32_t b, uint32_t c) = 0;
	virtual bool IsReady() = 0;
	virtual void Stop() = 0;
};
class cSnd1 : public FillOn<cSnd0, 11>
{
public:
	virtual uint32_t Get20() = 0;
	virtual void SetVolume(uint32_t volume) = 0;
	virtual void Set22(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool Get23() = 0;
};
class cRadioSound : public FillOn<cSnd1, 12>
{
public:
	virtual void SetSong(const cRZString *song, int flag) = 0;
};
class cRadioQI : public cIGZUnknown
{
public:
	virtual void Set(uint32_t a, uint32_t b) = 0;
};

// the message server (+0x68): slot 7 posts, slot 16 removes a target
class cMsgServer : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual bool PostData(uint32_t id, void *data, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual void S6() = 0;
	virtual bool Post(uint32_t id, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual void S8() = 0;
	virtual void S9() = 0;
	virtual void S10() = 0;
	virtual void S11() = 0;
	virtual void S12() = 0;
	virtual void S13() = 0;
	virtual void S14() = 0;
	virtual bool Add(void *target) = 0;
	virtual bool Remove(void *target) = 0;
};

// the framework (0x008793EC): slots 9-12
class cIGZFramework2
{
public:
	virtual void s00() {}
	virtual void s01() {}
	virtual void s02() {}
	virtual void s03() {}
	virtual void s04() {}
	virtual void s05() {}
	virtual void s06() {}
	virtual void s07() {}
	virtual void s08() {}
	virtual void AddToTick(cIGZSystemService *service) {}
	virtual void RemoveFromTick(cIGZSystemService *service) {}
	virtual void AddToOnIdle(cIGZSystemService *service) {}
	virtual void RemoveFromOnIdle(cIGZSystemService *service) {}
};
cIGZFramework2 *RZGetFramework();  // 0x008793EC

class cIGZRadio : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual cRadioSound *GetRadioSound() = 0;
	virtual bool PlaySong(const cIGZString &song) = 0;
	virtual void PlayNextSong(bool toggle) = 0;
	virtual bool GetCurrentStation(uint32_t &id) = 0;
	virtual bool GetCurrentStation(char *name) = 0;
	virtual cIGZRadioStation *GetStation(uint32_t id) = 0;
	virtual bool SetStation(uint32_t id) = 0;
	virtual cIGZRadioStation *GetStation(const char *name) = 0;
	virtual bool SetStation(const char *name, void *fade) = 0;
	virtual int32_t GetVolume() = 0;
	virtual bool SetVolume(uint32_t volume) = 0;
	virtual int32_t GetStationCount() = 0;
	virtual bool IsStationAvailable(const char *name) = 0;
	virtual bool AddStation(cIGZRadioStation *station) = 0;
	virtual bool RemoveStation(cIGZRadioStation *station, bool release) = 0;
	virtual bool RemoveStation(const char *name, bool release) = 0;
	virtual bool RemoveAllStations(bool release) = 0;
	virtual bool TurnOn(bool toggle) = 0;
	virtual bool IsOn() = 0;
	virtual void Mute(bool toggle) = 0;
	virtual bool GetOption(uint32_t option) = 0;
	virtual void SetOption(bool value, uint32_t option) = 0;
	virtual bool GetRadioDirectory(cIGZString &path) = 0;
	virtual cIGZString &SetRadioDirectory(const cIGZString &path) = 0;
	virtual void SetOnDemandState(bool state) = 0;
	virtual void StopPlayback() = 0;
	virtual bool GetCurrentSong(cRZString *song) = 0;
	virtual void SetCurrentSong(const cRZString &song) = 0;
	virtual bool IsPlaying() = 0;
	virtual void ReadSettings(void *settings) = 0;
	virtual void WriteSettings(void *settings) = 0;
};

// the language manager (+0x64): slot 15
class cLangMgr { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
	virtual bool GetLanguageDirectoryName(cRZString *out, uint32_t lang) = 0;
};

bool RZDirectoryExists(const cRZString &path);   // 0x0091B312 (cdecl)
extern const char *gRadioDirName;     // 0x00B16064

// message data (slots 9, 14, 28, 29 used) and the message itself

class cIGZService0054B7D5;

class cRZRadio : public cRZSystemService, public cIGZRadio, public cIGZMessageTarget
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
	virtual void SetSoundSystem(cMsgServer *server) { messages = server; }
	virtual bool IsFading();
	virtual bool SetupDiskStations();
	virtual bool DoesAtLeastOneSoundEntryExistForTheGivenDirectory(const cRZString &dir);
	virtual bool GetLanguageDirectoryName(uint32_t lang, cRZString *out);
	virtual void FinalRelease();

	// cIGZRadio
	virtual bool OnIdle();
	virtual cRadioSound *GetRadioSound() { return sound; }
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
	virtual bool GetOption(uint32_t option);
	virtual void SetOption(bool value, uint32_t option);
	virtual bool GetRadioDirectory(cIGZString &path);
	virtual cIGZString &SetRadioDirectory(const cIGZString &path);
	virtual void SetOnDemandState(bool state) { b70 = state; }
	virtual void StopPlayback();
	virtual bool GetCurrentSong(cRZString *song);
	virtual void SetCurrentSong(const cRZString &song);
	virtual bool IsPlaying();
	virtual void ReadSettings(void *settings);
	virtual void WriteSettings(void *settings);

	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);

	void NotifyStop();                 // 0x008D2C20
	void NotifyPlayNext(bool toggle);  // 0x008D2C39
	void NotifyVolume(uint32_t volume);     // 0x008D2C5F
	void NotifyChanged();              // 0x008D2C7D
	void NotifyStation(uint32_t a, uint32_t b);  // 0x008D2BFF
	void ApplyVolume(const cRZString *song);   // 0x008D3132
	void PostSong(const cRZString &song);       // 0x008D3BF8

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
	cLangMgr *languageManager;        // +0x64
	cMsgServer *messages;              // +0x68
	cRadioSound *sound;                // +0x6C
	bool b70, b71;                     // +0x70, +0x71
	cRZString f74;                     // +0x74
	bool playing;                      // +0x88
	bool b89;                          // +0x89
	uint32_t savedVolume;                   // +0x8C
};

#pragma code_seg(".text$008D35AB")
cRZRadio::cRZRadio() : cRZSystemService(0x1d07b39f, 0x7a116), initialized(false), refs(0), f2c(0), volume(0x400),
	muteCount(0), on(false), current(0), opt0(true), opt1(true), opt2(true), languageManager(0), messages(0),
	sound(0), b70(false), b71(false), playing(false), b89(false), savedVolume(0x400)
{
}

#pragma code_seg(".text$008D36EF")
cRZRadio::~cRZRadio()
{
}

#pragma code_seg()

bool RZFileExists(const cIGZString &path);   // 0x00919E96 (cRZFile::FileExists, static, cdecl)

struct sRadioSettings
{
	uint32_t volume, on, current, opt0, opt1, f14, opt2, f2c;
};

#pragma code_seg(".text$008D2A6E")
bool cRZRadio::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 1)
		*outPtr = static_cast<cIGZRadio *>(this);
	else if (iid == 0x287fb697)
		*outPtr = static_cast<cIGZSystemService *>(this);
	else if (iid == 0xe0510260)
		*outPtr = static_cast<cIGZRadio *>(this);
	else
		return false;
	AddRef();
	return true;
}

#pragma code_seg(".text$008D2AAF")
uint32_t cRZRadio::AddRef()
{
	return ++refs;
}

#pragma code_seg(".text$008D2AB6")
uint32_t cRZRadio::Release()
{
	if (refs > 1)
		return --refs;
	FinalRelease();
	return 0;
}

#pragma code_seg(".text$008D2ACB")
void cRZRadio::FinalRelease()
{
	Shutdown();
	delete this;
}

#pragma code_seg(".text$008D2A09")
bool cRZRadio::Shutdown()
{
	if (initialized)
	{
		RemoveAllStations(true);
		if (sound)
		{
			if (sound->IsReady())
				sound->Stop();
			sound->Release();
		}
		RZGetFramework()->RemoveFromTick(this);
		RZGetFramework()->RemoveFromOnIdle(this);
		if (messages)
			messages->Remove(static_cast<cIGZMessageTarget *>(this));
		initialized = false;
	}
	return true;
}

#pragma code_seg(".text$008D2BFF")
void cRZRadio::NotifyStation(uint32_t a, uint32_t b)
{
	if (messages)
		messages->Post(0x4ab186e9, a, b, 0, 0);
}

#pragma code_seg(".text$008D2C20")
void cRZRadio::NotifyStop()
{
	if (messages)
		messages->Post(0xab186e5, 0, 0, 0, 0);
}

#pragma code_seg(".text$008D2C39")
void cRZRadio::NotifyPlayNext(bool toggle)
{
	if (messages)
		messages->Post(0x6ab1a480, toggle != 0, 0, 0, 0);
}

#pragma code_seg(".text$008D2C5F")
void cRZRadio::NotifyVolume(uint32_t volume)
{
	if (messages)
		messages->Post(0xab1a61e, volume, 0, 0, 0);
}

#pragma code_seg(".text$008D2C7D")
void cRZRadio::NotifyChanged()
{
	if (messages)
		messages->Post(0xeab1a483, 0, 0, 0, 0);
}

#pragma code_seg(".text$008D2B70")
bool cRZRadio::IsOn()
{
	return on;
}

#pragma code_seg(".text$008D2B74")
void cRZRadio::SetOption(bool value, uint32_t option)
{
	if (option == 0)
		opt0 = value;
	else if (option == 1)
		opt1 = value;
	else if (option == 3)
		opt2 = value;
}

#pragma code_seg(".text$008D2BA3")
bool cRZRadio::GetOption(uint32_t option)
{
	if (option == 0)
		return opt0;
	if (option == 1)
		return opt1;
	if (option == 3)
		return opt2;
	return false;
}

#pragma code_seg(".text$008D2B3C")
void cRZRadio::WriteSettings(void *settings)
{
	sRadioSettings *out = (sRadioSettings *)settings;
	out->volume = volume;
	out->on = on;
	out->current = current;
	out->opt0 = opt0;
	out->opt1 = opt1;
	out->opt2 = opt2;
	out->f2c = f2c;
}

#pragma code_seg(".text$008D2BC9")
bool cRZRadio::RemoveStation(const char *name, bool release)
{
	cIGZRadioStation *station = GetStation(name);
	if (station)
		return RemoveStation(station, release);
	return false;
}

#pragma code_seg(".text$008D2BED")
bool cRZRadio::IsStationAvailable(const char *name)
{
	return GetStation(name) != 0;
}

#pragma code_seg(".text$008D2F21")
bool cRZRadio::TurnOn(bool toggle)
{
	if (toggle)
	{
		if (!on)
		{
			on = true;
			if (stations.empty())
				SetupDiskStations();
			if (!stations.empty() && sound)
			{
				stations[current]->SetStation();
				stations[current]->OnIdle();
				sound->SetVolume(volume);
			}
		}
	}
	else if (on)
	{
		on = false;
		if (sound)
			StopPlayback();
	}
	return true;
}

#pragma code_seg(".text$008D2F97")
void cRZRadio::Mute(bool toggle)
{
	if (toggle)
	{
		++muteCount;
		if (muteCount == 1 && volume > 0 && sound)
			NotifyVolume(0);
	}
	else if (muteCount > 0)
	{
		--muteCount;
		if (muteCount == 0 && savedVolume > 0 && sound)
			NotifyVolume(savedVolume);
	}
}

#pragma code_seg(".text$008D2FDC")
bool cRZRadio::SetVolume(uint32_t vol)
{
	if (vol > 0x400)
		vol = 0x400;
	volume = vol;
	savedVolume = vol;
	if (sound && muteCount <= 0)
		NotifyVolume(vol);
	return true;
}

#pragma code_seg(".text$008D300B")
bool cRZRadio::GetCurrentStation(uint32_t &id)
{
	if (!stations.empty())
	{
		id = current;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D3025")
bool cRZRadio::GetCurrentStation(char *name)
{
	if (!stations.empty())
	{
		stations[current]->GetStationCallSign(name);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D3048")
cIGZRadioStation *cRZRadio::GetStation(uint32_t id)
{
	if (id < stations.size())
		return stations[id];
	return 0;
}

#pragma code_seg(".text$008D3066")
bool cRZRadio::SetStation(uint32_t id)
{
	if (id != current)
	{
		stations[current]->UnsetStation();
		if (!b89)
			StopPlayback();
		if (!stations.empty())
		{
			if (id >= stations.size())
				id = stations.size() - 1;
			current = id;
			if (on)
				stations[id]->SetStation();
		}
	}
	return true;
}

#pragma code_seg(".text$008D30C7")
int32_t cRZRadio::GetStationCount()
{
	return stations.size();
}

#pragma code_seg(".text$008D30D1")
bool cRZRadio::OnIdle()
{
	if (on && !stations.empty())
	{
		NotifyChanged();
		if (!b70 && !IsFading())
		{
			if (b71)
			{
				b71 = false;
				StopPlayback();
			}
			return stations[current]->OnIdle();
		}
	}
	return false;
}

#pragma code_seg(".text$008D3122")
void cRZRadio::StopPlayback()
{
	NotifyStop();
}

#pragma code_seg(".text$008D312A")
void cRZRadio::PlayNextSong(bool toggle)
{
	NotifyPlayNext(toggle);
}

#pragma code_seg(".text$008D3651")
void cRZRadio::SetField64(cIGZService0054B7D5 *v)
{
	languageManager = (cLangMgr *)v;
}

#pragma code_seg(".text$008D365B")
bool cRZRadio::OnTick(uint32_t totalTickFrames)
{
	OnIdle();
	return true;
}

#pragma code_seg(".text$008D3668")
bool cRZRadio::IsPlaying()
{
	return playing;
}

#pragma code_seg(".text$008D366C")
bool cRZRadio::IsFading()
{
	return b89;
}

#pragma code_seg()

struct sStrP   // a cRZString whose destructor was never run as a virtual one
{
	uint32_t vp;
	std::string s;
	uint32_t rc;
	sStrP();   // 0x00578390
};

#pragma code_seg(".text$008D484A")
cIGZRadioStation *cRZRadio::GetStation(const char *name)
{
	sStrP want;
	sStrP have;
	want.s.assign(name, name + 4);
	have.s.assign((const char *)0xacc410, (const char *)0xacc414);
	int count = stations.size();
	for (int i = 0; i < count; i++)
	{
		stations[i]->GetStationCallSign((char *)have.s.c_str());
		if (want.s == have.s)
			return stations[i];
	}
	return 0;
}

#pragma code_seg()

#pragma code_seg(".text$008D2ADF")
void cRZRadio::ReadSettings(void *settings)
{
	sRadioSettings *in = (sRadioSettings *)settings;
	uint32_t vol = in->volume;
	uint32_t cur = in->current;
	bool wasOn = in->on != 0;
	opt0 = in->opt0 != 0;
	opt1 = in->opt1 != 0;
	opt2 = in->opt2 != 0;
	f2c = in->f2c;
	SetVolume(vol);
	SetStation(cur);
	TurnOn(wasOn);
}

#pragma code_seg(".text$008D3132")
void cRZRadio::ApplyVolume(const cRZString *song)
{
	cRadioQI *p = 0;
	if (sound->QueryInterface(0x09d002d2, (void **)&p))
		p->Set(0, 2);
	sound->SetSong(song, 1);
	sound->Play(volume, 0, 1);
	SetCurrentSong(*song);
	if (p)
		p->Release();
}

#pragma code_seg(".text$008D33FF")
bool cRZRadio::RemoveStation(cIGZRadioStation *station, bool release)
{
	std::vector<cIGZRadioStation *>::iterator it = std::find(stations.begin(), stations.end(), station);
	if (it != stations.end())
	{
		if (release)
			station->Release();
		stations.erase(it);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D3673")
cIGZString &cRZRadio::SetRadioDirectory(const cIGZString &path)
{
	cIGZString &d = directory;
	return d = path;
}

#pragma code_seg(".text$008D36D3")
bool cRZRadio::GetRadioDirectory(cIGZString &path)
{
	path.FromChar(directory.c_str(), directory.size());
	return true;
}

#pragma code_seg(".text$008D3733")
bool cRZRadio::RemoveAllStations(bool release)
{
	if (release)
	{
		for (std::vector<cIGZRadioStation *>::iterator p = stations.begin(), e = stations.end(); p != e; ++p)
			if (*p)
				(*p)->Release();
	}
	std::vector<cIGZRadioStation *> &v = stations;
	v.erase(v.begin(), v.end());
	return false;
}

#pragma code_seg(".text$008D38E5")
bool cRZRadio::AddStation(cIGZRadioStation *station)
{
	if (std::find(stations.begin(), stations.end(), station) == stations.end())
	{
		station->SetRadio(static_cast<cIGZRadio *>(this));
		station->Init();
		stations.push_back(station);
		if (stations.size() == 1 && IsOn())
		{
			GetStation(0u);
			OnIdle();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D3BF8")
void cRZRadio::PostSong(const cRZString &song)
{
	if (messages)
		messages->PostData(0xeab186df, new cRZString(song), 0, 0, 0, 0);
}

#pragma code_seg(".text$008D3D33")
bool cRZRadio::GetLanguageDirectoryName(uint32_t lang, cRZString *out)
{
	if (languageManager->GetLanguageDirectoryName(out, lang))
	{
		out->push_back(0x5c);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D3D5D")
bool cRZRadio::DoesAtLeastOneSoundEntryExistForTheGivenDirectory(const cRZString &dir)
{
	return RZDirectoryExists(dir + gRadioDirName);
}

#pragma code_seg(".text$008D3DC6")
bool cRZRadio::PlaySong(const cIGZString &song)
{
	bool r = false;
	if (RZFileExists(song))
	{
		PostSong((const cRZString &)song);
		r = true;
	}
	return r;
}

#pragma code_seg(".text$008D5092")
bool cRZRadio::GetCurrentSong(cRZString *song)
{
	if (playing)
		*song = f74;
	return true;
}

#pragma code_seg(".text$008D50AA")
void cRZRadio::SetCurrentSong(const cRZString &song)
{
	f74 = song;
}

#pragma code_seg()
