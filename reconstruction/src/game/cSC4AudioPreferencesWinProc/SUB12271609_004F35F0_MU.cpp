// cSC4AudioPreferencesWinProc_004F2140::HandleControlMessage: the controls of the audio preferences dialog.
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include <vector>
#include <list>
#include "cRZString.h"
#include "cIGZWinSlider.h"
#include "cIGZMessageServer2.h"
#include "cIGZWin.h"
#include "cISC4App.h"
#include "cSLString.h"
#include "cIGZRadio.h"
#include "cRZMessage2Standard.h"

extern cIGZMessageServer2 *gMessageServer_004F2140;   // 0x00B43CCC

class cIGZWinBtn_004F2140 : public cIGZUnknown
{
public:
#define SLOT_004F2140(n) virtual void vfn_##n() = 0;
#define SLOT4_004F2140(n) SLOT_004F2140(n##0) SLOT_004F2140(n##4) SLOT_004F2140(n##8) SLOT_004F2140(n##c)
	SLOT_004F2140(0x0c) SLOT4_004F2140(0x1) SLOT4_004F2140(0x2) SLOT4_004F2140(0x3) SLOT4_004F2140(0x4) SLOT4_004F2140(0x5) SLOT4_004F2140(0x6) SLOT4_004F2140(0x7) SLOT4_004F2140(0x8)
	SLOT4_004F2140(0x9) SLOT4_004F2140(0xa) SLOT4_004F2140(0xb) SLOT4_004F2140(0xc) SLOT4_004F2140(0xd) SLOT4_004F2140(0xe) SLOT4_004F2140(0xf) SLOT_004F2140(0x100) SLOT_004F2140(0x104) SLOT_004F2140(0x108)
	virtual bool GetFlag(int state) = 0;              // +0x10c
	virtual void SetFlag(int state, int value) = 0;     // +0x110
};

class cSoundPlayer_004F2140 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
	virtual void Play(int count, uint32_t soundID, int arg3, int arg4, int arg5) = 0;   // +0x2c
};
extern cSoundPlayer_004F2140 *gSoundPlayer_004F2140;   // 0x00B43CB8

extern cISC4App *gApp_004F2140;   // 0x00B43C94

class cIGZFrameWork_004F2140 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0;
	virtual bool GetSystemService(uint32_t serviceID, uint32_t iid, void **outPtr) = 0;   // +0x14
};
cIGZFrameWork_004F2140 *RZGetFrameWork_004F2140();   // 0x008793EC

// Holds the radio service for as long as it lives.
class cRadioPtr_004F2140
{
public:
	cRadioPtr_004F2140() : mService_004F2140(0)
	{
		cIGZFrameWork_004F2140 *frameWork = RZGetFrameWork_004F2140();
		if (frameWork)
			frameWork->GetSystemService(0x1d07b39f, 0xe0510260, (void **)&mService_004F2140);
	}
	~cRadioPtr_004F2140();   // 0x004EDF00
	operator cIGZRadio *() const { return mService_004F2140; }
	cIGZRadio *operator->() const { return mService_004F2140; }
private:
	cIGZRadio *mService_004F2140;
};

struct cSongEntry_004F2140
{
	int field_0x00;
	uint32_t titleID;
	int field_0x08;
	int field_0x0c;
};
struct cPlaylistInfo_004F2140
{
	int field_0x00;
	int field_0x04;
	std::vector<cSongEntry_004F2140> songs;       // +0x08
	int field_0x14;
	std::list<cRZString> excludedSongs;  // +0x18
	cRZString directory;                 // +0x1c
};
extern cPlaylistInfo_004F2140 gPlaylists_004F2140[2];      // 0x00B21A88
extern bool gPlaylistsRead_004F2140;              // 0x00B21A39
extern bool gPlaylistsChanged_004F2140;           // 0x00B21A38
extern uint32_t gMinSoundVolume_004F2140;         // 0x00B21A40
extern uint32_t gMinMusicVolume_004F2140;         // 0x00B21A3C
extern uint32_t kFirstSongButton_004F2140[2];     // 0x00B0987C

struct cAudioSettings_004F2140
{
	bool enabled;             // +0x00
	uint32_t soundVolume;     // +0x04
	uint32_t musicVolume;     // +0x08
	int quality;              // +0x0c
	char pad_0x10[0x18];
	bool regionSongs[0x1e];   // +0x28
	bool citySongs[0x1e];     // +0x46
	bool playListedSongs;     // +0x64
};
struct cAudioPreferences_004F2140
{
	int field_0x00;
	cAudioSettings_004F2140 settings;
};
extern cAudioPreferences_004F2140 *gAudioPreferences_004F2140;   // 0x00B43CD8

uint32_t SliderToVolume_004F2140(int position, int slider);          // 0x004F1F90
void StaticInit_004F2140();                                        // 0x004F2B70
void ReadPlaylistInfoFromExemplar_004F2140(int playlist);            // 0x004F2910
void SendPlaylistMessage_004F2140(uint32_t type, int data1, int data2);   // 0x004F20E0
cPlaylistInfo_004F2140 *GetPlaylistInfo_004F2140(int playlist);               // 0x004F1F70

inline void ReadPlaylists_004F2140()
{
	if (!gPlaylistsRead_004F2140)
	{
		gPlaylistsRead_004F2140 = true;
		gPlaylistsChanged_004F2140 = false;
		StaticInit_004F2140();
		ReadPlaylistInfoFromExemplar_004F2140(0);
		ReadPlaylistInfoFromExemplar_004F2140(1);
	}
}

// The flags of the songs of one playlist, one per song.
inline bool *GetSongFlags_004F2140(int playlist)
{
	bool *songFlags = 0;
	switch (playlist)
	{
	case 1:
		songFlags = gAudioPreferences_004F2140->settings.regionSongs;
		break;
	case 0:
		songFlags = gAudioPreferences_004F2140->settings.citySongs;
		break;
	}
	return songFlags;
}

// The integrated 0x004F3410, expanded here for both playlists.
inline void UpdateExclusionList_004F2140(int playlist)
{
	ReadPlaylists_004F2140();
	cPlaylistInfo_004F2140 *info = 0;
	if (playlist >= 0 && playlist < 2)
		info = &gPlaylists_004F2140[playlist];
	bool *songFlags = GetSongFlags_004F2140(playlist);
	bool playListed = gAudioPreferences_004F2140->settings.playListedSongs;
	if (info && songFlags)
	{
		int count = info->songs.size();
		info->excludedSongs.clear();
		for (int i = 0; i < count; i++)
		{
			if (playListed != songFlags[i])
			{
				cRZString title_004F2140(cSLString(0x8a635d24, info->songs[i].titleID, true));
				info->excludedSongs.push_back(title_004F2140);
			}
		}
		cRZMessage2Standard *message = new cRZMessage2Standard();
		message->AddRef();
		message->SetType(0xa611b34);
		switch (playlist)
		{
		case 1:
			message->SetData1(0);
			break;
		case 0:
			message->SetData1(1);
			break;
		}
		message->SetVoid2(&info->excludedSongs);
		message->SetData3(playListed);
		gMessageServer_004F2140->MessagePost(message, 0);
		message->Release();
	}
}

struct tGridCell_004F2140 { int column, row; };
// The list of songs in the dialog.
class cIGZWinGrid_004F2140
{
public:
	virtual void vfn_0x00_004F2140(); virtual void vfn_0x04_004F2140(); virtual void vfn_0x08_004F2140(); virtual void vfn_0x0c_004F2140();
	virtual void vfn_0x10_004F2140(); virtual void vfn_0x14_004F2140(); virtual void vfn_0x18_004F2140(); virtual void vfn_0x1c_004F2140();
	virtual void vfn_0x20_004F2140(); virtual void vfn_0x24_004F2140(); virtual void vfn_0x28_004F2140(); virtual void vfn_0x2c_004F2140();
	virtual void vfn_0x30_004F2140(); virtual void vfn_0x34_004F2140(); virtual void vfn_0x38_004F2140(); virtual void vfn_0x3c_004F2140();
	virtual void vfn_0x40_004F2140(); virtual void vfn_0x44_004F2140(); virtual void vfn_0x48_004F2140(); virtual void vfn_0x4c_004F2140();
	virtual void vfn_0x50_004F2140(); virtual void vfn_0x54_004F2140(); virtual void vfn_0x58_004F2140(); virtual void vfn_0x5c_004F2140();
	virtual void vfn_0x60_004F2140(); virtual void vfn_0x64_004F2140(); virtual void vfn_0x68_004F2140(); virtual void vfn_0x6c_004F2140();
	virtual void vfn_0x70_004F2140(); virtual void vfn_0x74_004F2140(); virtual void vfn_0x78_004F2140(); virtual void vfn_0x7c_004F2140();
	virtual void vfn_0x80_004F2140(); virtual void vfn_0x84_004F2140(); virtual void vfn_0x88_004F2140(); virtual void vfn_0x8c_004F2140();
	virtual void vfn_0x90_004F2140(); virtual void vfn_0x94_004F2140(); virtual void vfn_0x98_004F2140(); virtual void vfn_0x9c_004F2140();
	virtual int GetSelectionCount();                          // +0xa0
	virtual void GetSelection(tGridCell_004F2140 *cells, int *count);  // +0xa4
};
class cSC4AudioPreferencesWinProc_004F2140
{
public:
	virtual bool QueryInterface(uint32_t riid, void **outPtr);
	bool HandleControlMessage(uint32_t controlID, cIGZWin *window, int value);
	void UpdateSoundSys_004F2140();                          // 0x004F2230
	void UpdatePreferences_004F2140(cAudioSettings_004F2140 *settings);  // 0x004F2520
	void EndDialog_004F2140();                                  // 0x004F2480
	bool IsSongEnabled_004F2140(cIGZString *name);              // 0x004F2D70

	// The integrated 0x004F2370 and 0x004F23D0: cl has to see that they leave the playlist and the row alone.
	bool GetSelectedRow_004F2140(int *row)
	{
		bool found = false;
		if (mSongGrid && mSongGrid->GetSelectionCount() > 0)
		{
			int count = 1;
			tGridCell_004F2140 cell;
			mSongGrid->GetSelection(&cell, &count);
			if (count > 0)
			{
				*row = cell.row;
				found = true;
			}
		}
		return found;
	}
	cSongEntry_004F2140 *GetSongAtRow_004F2140(int *row, int *playlist)
	{
		cSongEntry_004F2140 *song = 0;
		if (*row >= 0)
		{
			int count = gPlaylists_004F2140[0].songs.size();
			if (*row < count)
			{
				*playlist = 0;
				return &gPlaylists_004F2140[0].songs[*row];
			}
			*row -= count;
			if ((uint32_t)*row < gPlaylists_004F2140[1].songs.size())
			{
				*playlist = 1;
				song = &gPlaylists_004F2140[1].songs[*row];
			}
		}
		return song;
	}
private:
	int field_0x04;
	cRZAutoRefCount<cIGZWinGrid_004F2140> mSongGrid;   // +0x08
	bool mPreviewing;                // +0x0c
	int field_0x10;
	cAudioSettings_004F2140 mSavedSettings;   // +0x14
};

// The ID of the button of the first song of a playlist; the other songs follow it.
inline uint32_t FirstSongButton_004F2140(int playlist)
{
	return kFirstSongButton_004F2140[playlist];
}

// Switches one song of a playlist on or off.
inline void SetSongFlag_004F2140(int playlist, int song, bool enabled)
{
	GetSongFlags_004F2140(playlist)[song] = enabled;
}
#pragma code_seg(".text$004F2140")
static __declspec(noinline) bool IsButtonChecked_004F2140(cIGZWin *window, uint32_t buttonID)
{
	bool checked = false;
	if (window)
	{
		cRZAutoRefCount<cIGZWinBtn_004F2140> button;
		if (window->GetChildAsRecursive(buttonID, 0x22ba0121, button.AsPPVoid()))
			checked = button->GetFlag(2);
		button = 0;
	}
	return checked;
}
#pragma code_seg(".text$004F21B0")
static __declspec(noinline) void CheckButton_004F2140(cIGZWin *window, uint32_t buttonID, int checked)
{
	if (window)
	{
		cRZAutoRefCount<cIGZWinBtn_004F2140> button;
		if (window->GetChildAsRecursive(buttonID, 0x22ba0121, button.AsPPVoid()))
			button->SetFlag(2, checked);
		button = 0;
	}
}
#pragma code_seg(".text$004F35F0")
bool cSC4AudioPreferencesWinProc_004F2140::HandleControlMessage(uint32_t controlID, cIGZWin *window, int value)
{
	cAudioSettings_004F2140 &settings = gAudioPreferences_004F2140->settings;
	switch (controlID)
	{
	case 0x8a550c53:
	{
		cIGZWinSlider *slider = 0;
		if (!window->GetChildAsRecursive(0x8a550c53, 0x21325207, (void **)&slider))
			break;
		int position = slider->GetValue();   // read before the slider is released
		slider->Release();
		uint32_t volume = SliderToVolume_004F2140(position, 0);
		settings.soundVolume = volume > gMinSoundVolume_004F2140 ? volume : 0;
		UpdateSoundSys_004F2140();
		return true;
	}
	case 0x8a550c51:
	{
		cIGZWinSlider *slider = 0;
		if (!window->GetChildAsRecursive(0x8a550c51, 0x21325207, (void **)&slider))
			break;
		int position = slider->GetValue();   // read before the slider is released
		slider->Release();
		uint32_t volume = SliderToVolume_004F2140(position, 1);
		settings.musicVolume = volume > gMinMusicVolume_004F2140 ? volume : 0;
		UpdateSoundSys_004F2140();
		return true;
	}
	case 0x8a550c52:
		settings.enabled = reinterpret_cast<bool &>(value);
		UpdateSoundSys_004F2140();
		return true;
	case 0x8a550c50:
		settings.quality = value;
		UpdateSoundSys_004F2140();
		UpdateExclusionList_004F2140(0);
		UpdateExclusionList_004F2140(1);
		return true;
	case 0x8a550c56:
	{
		CheckButton_004F2140(window, 0x8a550c57, 0);
		cRZAutoRefCount<cSoundPlayer_004F2140> player_004F2140(gSoundPlayer_004F2140);
		if (player_004F2140)
			player_004F2140->Play(1, 0x8a5c324a, 0, 0, 0);
		int row;
		int playlist;
		if (GetSelectedRow_004F2140(&row) && GetSongAtRow_004F2140(&row, &playlist) && IsButtonChecked_004F2140(window, FirstSongButton_004F2140(playlist) + row))
			CheckButton_004F2140(window, 0x8a550c57, 1);
		return true;
	}
	case 0x8a550c57:
	{
		if (!mPreviewing)
		{
			mPreviewing = true;
			SendPlaylistMessage_004F2140(0xaa650861, 1, 0);
		}
		int row = 1;
		int playlist;
		if (!GetSelectedRow_004F2140(&row) || !GetSongAtRow_004F2140(&row, &playlist))
			break;
		cPlaylistInfo_004F2140 *info = GetPlaylistInfo_004F2140(playlist);
		cRZString title_004F2140(cSLString(0x8a635d24, info->songs[row].titleID, true));
		cRZString *path = new cRZString(info->directory + title_004F2140);
		path->AddRef();
		cRZMessage2Standard *message = new cRZMessage2Standard();
		message->AddRef();
		message->SetType(0xaa611b6e);
		message->SetVoid1(path);
		gMessageServer_004F2140->MessagePost(message, 0);
		message->Release();
		return true;
	}
	case 0x8a550c58:
		if (!mPreviewing)
		{
			mPreviewing = true;
			SendPlaylistMessage_004F2140(0xaa650861, 1, 0);
		}
		SendPlaylistMessage_004F2140(0x2a611b51, 0, 0);
		return true;
	case 0x8a550c5a:
		settings.playListedSongs = reinterpret_cast<bool &>(value);
		return true;
	case 0xea5509e3:
	{
		UpdatePreferences_004F2140(&mSavedSettings);
		cIGZMessageServer2 *server = gMessageServer_004F2140;   // loaded before the message is allocated
		cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard());
		message->SetType(0x231bbf91);
		server->MessagePost(message, 0);
		EndDialog_004F2140();
		return true;
	}
	default:
		if (controlID >= FirstSongButton_004F2140(0) && controlID <= FirstSongButton_004F2140(0) + 0x1e)
		{
			uint32_t song = controlID - FirstSongButton_004F2140(0);
			SetSongFlag_004F2140(0, song, reinterpret_cast<bool &>(value));
			return true;
		}
		if (controlID >= FirstSongButton_004F2140(1) && controlID <= FirstSongButton_004F2140(1) + 0x1e)
		{
			uint32_t song = controlID - FirstSongButton_004F2140(1);
			SetSongFlag_004F2140(1, song, reinterpret_cast<bool &>(value));
			return true;
		}
		break;
	case 0xea5509e4:
	{
		cRZAutoRefCount<cISC4App> app(gApp_004F2140);
		if (app)
		{
			app->SavePreferences();
			app = 0;
		}
		UpdateExclusionList_004F2140(0);
		UpdateExclusionList_004F2140(1);
		cRadioPtr_004F2140 radio;
		if (radio)
		{
			cRZString song;
			if (radio->GetCurrentSong(song) && !IsSongEnabled_004F2140(&song))
				SendPlaylistMessage_004F2140(0x2a611b51, 0, 0);
		}
		cIGZMessageServer2 *server = gMessageServer_004F2140;   // loaded before the message is allocated
		cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard());
		message->SetType(0x231bbf91);
		server->MessagePost(message, 0);
		EndDialog_004F2140();
		break;
	}
	}
	return true;
}
#pragma code_seg()

// Smart pointer that releases a GZCOM interface when it goes out of scope.
template <class T> class cRZAutoRefCount_004F44C0
{
public:
	cRZAutoRefCount_004F44C0() : p(0) {}
	cRZAutoRefCount_004F44C0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount_004F44C0()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount_004F44C0 &operator=(T *q)
	{
		if (q != p)
		{
			T *old = p;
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
struct cResourceKey_004F44C0
{
	cResourceKey_004F44C0(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};
class cSLString_004F44C0 : public cRZString
{
public:
	cSLString_004F44C0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
private:
	uint32_t mKey[3];
};
class cIGZBuffer;
// Loads an image resource and holds its buffer.
class cSLBuffer_004F44C0
{
public:
	cSLBuffer_004F44C0(const cResourceKey_004F44C0 &key, int arg2, bool arg3);   // 0x00602B00
	virtual ~cSLBuffer_004F44C0();                                      // 0x00602BE0
	cIGZBuffer *mBuffer;     // +0x04
private:
	cResourceKey_004F44C0 mKey;       // +0x08
	cRZString mName;         // +0x14
	int field_0x28;
	bool field_0x2c;
};
#define SLOT(n) virtual void vfn_##n() = 0;
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cIGZWin_004F44C0;
class cIGZWinGen : public cIGZUnknown
{
public:
	virtual cIGZWin_004F44C0 *AsIGZWin() = 0;   // +0x0c
};
class cIGZWin_004F44C0 : public cIGZUnknown
{
public:
	SLOT(0x0c)
	SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT(0x90)
	virtual bool GetChildAsRecursive(uint32_t childID, uint32_t iid, void **outPtr) = 0;   // +0x94
	SLOT(0x98) SLOT(0x9c) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf) SLOT4(0x10)
	virtual void SetFlag(int flag, bool on) = 0;                    // +0x110
	SLOT(0x114) SLOT(0x118) SLOT(0x11c) SLOT4(0x12) SLOT4(0x13) SLOT4(0x14) SLOT(0x150) SLOT(0x154)
	virtual void SetNotificationTarget(cIGZWin_004F44C0 *target) = 0;        // +0x158
	SLOT(0x15c) SLOT4(0x16) SLOT4(0x17) SLOT4(0x18) SLOT4(0x19) SLOT(0x1a0) SLOT(0x1a4) SLOT(0x1a8)
	virtual void SetFillColor(int red, int green, int blue) = 0;    // +0x1ac
};
class cIGZWinBtn : public cIGZUnknown
{
public:
	virtual cIGZWin_004F44C0 *AsIGZWin() = 0;                         // +0x0c
	SLOT(0x10)
	virtual void vfn_0x14(int arg1, int arg2) = 0;           // +0x14
	SLOT(0x18) SLOT(0x1c) SLOT(0x20)
	virtual void SetChecked(bool on) = 0;                    // +0x24
	SLOT(0x28) SLOT(0x2c)
	virtual void vfn_0x30(int arg1, int arg2, int arg3) = 0; // +0x30
	SLOT(0x34) SLOT(0x38) SLOT(0x3c) SLOT(0x40)
	virtual void SetBuffer(cIGZBuffer *image) = 0;            // +0x44
	SLOT(0x48) SLOT(0x4c) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT(0xb0)
	virtual void SetSoundID(int event, uint32_t soundID) = 0;  // +0xb4
	SLOT(0xb8)
	virtual void SetID(uint32_t id) = 0;                     // +0xbc
};
#undef SLOT
#undef SLOT
#define SLOT(n) virtual void vfn_##n();
// The button implementation; only its size and constructor are used here.
class cGZWinBtn : public cIGZWinBtn
{
public:
	cGZWinBtn();                                   // 0x009B1C27
	static void *operator new(unsigned int size);  // 0x005E55E0
	virtual bool QueryInterface(uint32_t riid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin_004F44C0 *AsIGZWin();
	SLOT(0x10)
	virtual void vfn_0x14(int arg1, int arg2);
	SLOT(0x18) SLOT(0x1c) SLOT(0x20)
	virtual void SetChecked(bool on);
	SLOT(0x28) SLOT(0x2c)
	virtual void vfn_0x30(int arg1, int arg2, int arg3);
	SLOT(0x34) SLOT(0x38) SLOT(0x3c) SLOT(0x40)
	virtual void SetBuffer(cIGZBuffer *image);
	SLOT(0x48) SLOT(0x4c) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT(0xb0)
	virtual void SetSoundID(int event, uint32_t soundID);
	SLOT(0xb8)
	virtual void SetID(uint32_t id);
private:
	char pad_0x04[0x1b4 - 4];
};
#undef SLOT
#undef SLOT
#define SLOT(n) virtual void vfn_##n() = 0;
class cIGZWinSlider_004F44C0 : public cIGZUnknown
{
public:
	virtual cIGZWin_004F44C0 *AsIGZWin() = 0;          // +0x0c
	virtual int GetValue() = 0;               // +0x10
	virtual void SetValue(int value) = 0;     // +0x14
	virtual void SetMinimumValue(int value) = 0;   // +0x18
	SLOT(0x1c)
	virtual void SetMaximumValue(int value) = 0;   // +0x20
};
class cIGZWinGrid : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT(0x10)
	virtual cIGZWin_004F44C0 *AsIGZWin() = 0;                      // +0x14
	SLOT(0x18) SLOT(0x1c) SLOT(0x20) SLOT(0x24)
	virtual void SetFlag(uint32_t flag) = 0;          // +0x28
	SLOT(0x2c)
	virtual void ClearFlag(uint32_t flag) = 0;        // +0x30
	SLOT(0x34) SLOT(0x38) SLOT(0x3c) SLOT(0x40)
	virtual void SetDefaultFontColor(uint32_t color, int which) = 0; // +0x44
	SLOT(0x48) SLOT(0x4c) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT(0x90) SLOT(0x94) SLOT(0x98)
	virtual void vfn_0x9c(int arg1, int arg2) = 0;        // +0x9c
	SLOT4(0xa) SLOT(0xb0) SLOT(0xb4)
	virtual void vfn_0xb8() = 0;                          // +0xb8
	SLOT(0xbc) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf) SLOT(0x100)
	virtual void vfn_0x104(int arg1, int arg2, int arg3) = 0;   // +0x104
	SLOT(0x108) SLOT(0x10c) SLOT4(0x11) SLOT4(0x12) SLOT4(0x13) SLOT4(0x14) SLOT4(0x15) SLOT4(0x16) SLOT4(0x17)
	SLOT(0x180) SLOT(0x184)
	virtual void vfn_0x188() = 0;                         // +0x188
	SLOT(0x18c) SLOT4(0x19) SLOT4(0x1a) SLOT4(0x1b)
	virtual void SetCellTextValue(int column, int row, const char *text, uint32_t length, int arg5, int arg6) = 0;   // +0x1c0
	SLOT(0x1c4) SLOT(0x1c8) SLOT(0x1cc)
	virtual void SetCellWindow(int column, int row, cIGZWin_004F44C0 *window, int arg4, int arg5, int arg6) = 0;         // +0x1d0
};
class cIGZGraphicSystem : public cIGZUnknown
{
public:
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT(0x80) SLOT(0x84)
	virtual uint32_t MakeColor(int red, int green, int blue) = 0;   // +0x88
};
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
#undef SLOT4
#undef SLOT
// Filled by 0x004F2910 from the playlist exemplar.
struct cSongEntry_004F44C0
{
	uint32_t property;
	uint32_t fileID;    // +0x04
	uint32_t titleID;   // +0x08
	bool enabled;       // +0x0c
};
struct cPlaylistInfo_004F44C0
{
	int field_0x00;
	int field_0x04;
	std::vector<cSongEntry_004F44C0> songs;       // +0x08
	int field_0x14;
	std::list<cRZString> excludedSongs;  // +0x18
	cRZString directory;                 // +0x1c
};
extern cPlaylistInfo_004F44C0 gPlaylists_004F44C0[2];      // 0x00B21A88
extern bool gPlaylistsChanged_004F44C0;           // 0x00B21A38
extern uint32_t gMinMusicVolume_004F44C0;         // 0x00B21A3C
extern uint32_t gMinSoundVolume_004F44C0;         // 0x00B21A40
extern uint32_t kFirstSongButton_004F44C0[2];     // 0x00B0987C
extern uint32_t kMaxMusicVolume_004F44C0;         // 0x00B09884
extern uint32_t kMaxSoundVolume_004F44C0;         // 0x00B09888
// The flags are bytes, not bools: the binary converts each one (test, setne) before it passes it on.
struct cAudioSettings_004F44C0
{
	uint8_t enabled;          // +0x00
	uint32_t soundVolume;     // +0x04
	uint32_t musicVolume;     // +0x08
	int quality;              // +0x0c
	char pad_0x10[0x18];
	uint8_t regionSongs[0x1e];   // +0x28
	uint8_t citySongs[0x1e];     // +0x46
	uint8_t playListedSongs;     // +0x64

	cAudioSettings_004F44C0 &operator=(const cAudioSettings_004F44C0 &other)
	{
		enabled = other.enabled;
		soundVolume = other.soundVolume;
		quality = other.quality;
		musicVolume = other.musicVolume;
		playListedSongs = other.playListedSongs;
		memcpy(citySongs, other.citySongs, sizeof(citySongs));
		memcpy(regionSongs, other.regionSongs, sizeof(regionSongs));
		return *this;
	}
};
struct cAudioPreferences_004F44C0
{
	int field_0x00;
	cAudioSettings_004F44C0 settings;
};
extern cAudioPreferences_004F44C0 *gAudioPreferences_004F44C0;   // 0x00B43CD8
bool __fastcall HasUnlistedMusicFiles_004F44C0(int playlist);   // 0x004F31C0
template <class T> inline void NotifyDialog_004F44C0(T *control, cIGZWinGen *dialog)
{
	control->AsIGZWin()->SetNotificationTarget(dialog->AsIGZWin());
}
class cSC4AudioPreferencesWinProc_004F44C0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **outPtr);
	void InsertMusicList();
	bool AudioFileExists(int playlist, uint32_t fileID);   // 0x004F2A70
	__forceinline void InsertSongs(int playlist, const uint8_t *songFlags, int firstRow);
private:
	cRZAutoRefCount_004F44C0<cIGZWinGen> mWindow;        // +0x04
	cRZAutoRefCount_004F44C0<cIGZWinGrid> mSongGrid;  // +0x08
	bool mPreviewing;                        // +0x0c
	int field_0x10;
	cAudioSettings_004F44C0 mSavedSettings;           // +0x14
};
#pragma code_seg()
// codegen-only: the button of one row of the song list. Unlike the pointers to the dialog's own controls (which store 0 plainly) this one
// is not a known 0 for cl at the loop head: its member is a small struct that the constructor value-initialises. The type is
// inferred from this function only.
class cSongButtonRef_004F44C0
{
public:
	cSongButtonRef_004F44C0() : mHeld() {}
	~cSongButtonRef_004F44C0()
	{
		if (mHeld.button)
			mHeld.button->Release();
	}
	cSongButtonRef_004F44C0 &operator=(cIGZWinBtn *button)
	{
		if (button != mHeld.button)
		{
			cIGZWinBtn *old = mHeld.button;
			if (button)
				button->AddRef();
			mHeld.button = button;
			if (old)
				old->Release();
		}
		return *this;
	}
	cIGZWinBtn *operator->() const { return mHeld.button; }
	operator cIGZWinBtn *() const { return mHeld.button; }
private:
	struct { cIGZWinBtn *button; } mHeld;
};
#pragma code_seg(".text$004F44C0")
// Adds the songs of one playlist to the grid, from firstRow on. The original has it expanded for both playlists.
__forceinline void cSC4AudioPreferencesWinProc_004F44C0::InsertSongs(int playlist, const uint8_t *songFlags, int firstRow)
{
	// codegen-only: the test of the playlist is inferred. Both callers pass a constant, so it leaves no code, but it is the third
	// condition around the title: at two cl expands the string's default constructor, the original calls it (00578390).
	if (songFlags && playlist < 2)
	{
		// codegen-only: row and i advance together (row == firstRow + i), so the loop could be written with either. The binary keeps
		// both counters; that the songs are read with row - firstRow and the grid rows are firstRow + i is inferred from its registers.
		int row = firstRow;
		int i = 0;
		cSongButtonRef_004F44C0 songButton;
		cResourceKey_004F44C0 imageKey(0x856ddbac, 0x46a006b0, 0x14416244);
		cSLBuffer_004F44C0 image(imageKey, 1, false);
		cIGZBuffer *buffer = image.mBuffer;
		std::vector<cSongEntry_004F44C0> &songs = gPlaylists_004F44C0[playlist].songs;
		if (songs.begin() != songs.end())
		{
			std::vector<cSongEntry_004F44C0>::iterator end = songs.end();
			cRZString title;
			std::vector<cSongEntry_004F44C0>::iterator first = songs.begin();
			while (first + (row - firstRow) != end && i < 0x1e)
			{
				uint8_t exists = AudioFileExists(playlist, first[row - firstRow].fileID);
				title = cSLString_004F44C0(0x8a635d24, first[row - firstRow].titleID, true);
				songButton = new cGZWinBtn();
				songButton->AddRef();
				songButton->vfn_0x30(4, 0, 0);
				songButton->SetID(kFirstSongButton_004F44C0[playlist] + (row - firstRow));
				songButton->SetChecked(songFlags[row - firstRow]);
				songButton->SetBuffer(buffer);
				songButton->vfn_0x14(4, 0);
				NotifyDialog_004F44C0<cIGZWinBtn>(songButton, mWindow);
				songButton->AsIGZWin()->SetFlag(2, exists);
				songButton->SetSoundID(2, 0x8a5c324a);
				mSongGrid->SetCellTextValue(0, firstRow + i, title.ToChar(), title.Strlen(), 1, 0);
				mSongGrid->SetCellWindow(1, firstRow + i, songButton->AsIGZWin(), 0, 1, 1);
				songButton->Release();
				songButton = 0;
				++row;
				++i;
			}
		}
	}
}
void cSC4AudioPreferencesWinProc_004F44C0::InsertMusicList()
{
	gPlaylistsChanged_004F44C0 = true;
	mSavedSettings = gAudioPreferences_004F44C0->settings;
	cIGZWin_004F44C0 *window = mWindow->AsIGZWin();
	cRZAutoRefCount_004F44C0<cIGZWinBtn> button;
	cRZAutoRefCount_004F44C0<cIGZWinSlider_004F44C0> slider;
	CheckButton_004F2140(reinterpret_cast<cIGZWin *>(window), 0x8a550c57, false);
	if (window->GetChildAsRecursive(0x8a550c57, 0x8810, button.AsPPVoid()))
	{
		NotifyDialog_004F44C0<cIGZWinBtn>(button, mWindow);
		button = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c58, 0x8810, button.AsPPVoid()))
	{
		NotifyDialog_004F44C0<cIGZWinBtn>(button, mWindow);
		button = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c5a, 0x8810, button.AsPPVoid()))
	{
		button->SetChecked(mSavedSettings.playListedSongs);
		cIGZWin_004F44C0 *buttonWindow = button->AsIGZWin();   // fetched before the directories are read
		bool hasUnlisted = HasUnlistedMusicFiles_004F44C0(1);
		if (!hasUnlisted)
			hasUnlisted = HasUnlistedMusicFiles_004F44C0(0);
		buttonWindow->SetFlag(2, hasUnlisted);
		NotifyDialog_004F44C0<cIGZWinBtn>(button, mWindow);
		button = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c52, 0x8810, button.AsPPVoid()))
	{
		button->SetChecked(mSavedSettings.enabled);
		NotifyDialog_004F44C0<cIGZWinBtn>(button, mWindow);
		button = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c50, 0x8810, button.AsPPVoid()))
	{
		button->SetChecked(mSavedSettings.quality != 0);
		NotifyDialog_004F44C0<cIGZWinBtn>(button, mWindow);
		button = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c51, 0x21325207, slider.AsPPVoid()))
	{
		uint32_t volume = mSavedSettings.musicVolume;
		slider->SetMinimumValue(0);
		slider->SetMaximumValue(1000);
		NotifyDialog_004F44C0<cIGZWinSlider_004F44C0>(slider, mWindow);
		if (volume > kMaxMusicVolume_004F44C0)
			volume = kMaxMusicVolume_004F44C0;
		else if (volume < gMinMusicVolume_004F44C0)
		{
			volume = gMinMusicVolume_004F44C0;
			mSavedSettings.musicVolume = 0;
		}
		int position;
		if (volume <= gMinMusicVolume_004F44C0)
			position = 0;
		else if (volume >= 1000)
			position = 1000;
		else
			position = (int)((float)(volume - gMinMusicVolume_004F44C0) / (float)(kMaxMusicVolume_004F44C0 - gMinMusicVolume_004F44C0) * 1000.0f);
		slider->SetValue(position);
		slider = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c53, 0x21325207, slider.AsPPVoid()))
	{
		uint32_t volume = mSavedSettings.soundVolume;
		slider->SetMinimumValue(0);
		slider->SetMaximumValue(1000);
		NotifyDialog_004F44C0<cIGZWinSlider_004F44C0>(slider, mWindow);
		if (volume > kMaxSoundVolume_004F44C0)
			volume = kMaxSoundVolume_004F44C0;
		else if (volume < gMinSoundVolume_004F44C0)
			mSavedSettings.soundVolume = 0;
		int position;
		if (volume <= gMinSoundVolume_004F44C0)
			position = 0;
		else if (volume >= 1000)
			position = 1000;
		else
			position = (int)((float)(volume - gMinSoundVolume_004F44C0) / (float)(kMaxSoundVolume_004F44C0 - gMinSoundVolume_004F44C0) * 1000.0f);
		slider->SetValue(position);
		slider = 0;
	}
	if (window->GetChildAsRecursive(0x8a550c56, 0xdaa6b9be, mSongGrid.AsPPVoid()))
	{
		mSongGrid->vfn_0xb8();
		mSongGrid->vfn_0x188();
		mSongGrid->ClearFlag(2);
		mSongGrid->ClearFlag(0x8000);
		mSongGrid->SetFlag(0x2000);
		mSongGrid->SetFlag(0x80000);
		mSongGrid->vfn_0x9c(2, 1);
		mSongGrid->AsIGZWin()->SetFillColor(0xed, 0xf3, 0xf0);
		// all three colours are made before the grid gets the first one
		uint32_t backColor = RZGetGraphicSystem()->MakeColor(0xed, 0xf3, 0xf0);
		uint32_t selectedColor = RZGetGraphicSystem()->MakeColor(0, 0, 0xff);
		uint32_t selectedTextColor = RZGetGraphicSystem()->MakeColor(0xff, 0xff, 0xff);
		mSongGrid->AsIGZWin()->SetFlag(0x20000, true);
		mSongGrid->SetDefaultFontColor(backColor, 1);
		mSongGrid->SetDefaultFontColor(selectedColor, 5);
		mSongGrid->SetDefaultFontColor(selectedTextColor, 4);
		mSongGrid->vfn_0x104(0, 1, 0xff);

		InsertSongs(0, gAudioPreferences_004F44C0->settings.citySongs, 0);
		InsertSongs(1, gAudioPreferences_004F44C0->settings.regionSongs, gPlaylists_004F44C0[0].songs.size());
		mSongGrid->vfn_0xb8();
		NotifyDialog_004F44C0<cIGZWinGrid>(mSongGrid, mWindow);
	}
}
#pragma code_seg()
