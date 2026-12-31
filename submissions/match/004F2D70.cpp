// cSC4AudioPreferencesWinProc::IsSongEnabled: whether a song file is switched on in the audio preferences.
#include <string.h>
#include <string>
#include <vector>
#include <list>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
#include "cSLString.h"
#include "cISC4App.h"

extern cISC4App *gApp;   // 0x00B43C94

struct cSongEntry
{
	int field_0x00;
	uint32_t titleID;
	int field_0x08;
	int field_0x0c;
};
struct cPlaylistInfo
{
	int field_0x00;
	int field_0x04;
	std::vector<cSongEntry> songs;       // +0x08
	int field_0x14;
	std::list<cRZString> excludedSongs;  // +0x18
	cRZString directory;                 // +0x1c
};
extern cPlaylistInfo gPlaylists[2];      // 0x00B21A88: region music, mayor music

struct cAudioPreferences
{
	char pad_0x00[0x2c];
	uint8_t mayorSongs[0x1e];    // +0x2c, one flag for each song
	uint8_t regionSongs[0x1e];   // +0x4a; the integrated 0x004F35F0 has the names of these two arrays the other way round
};
extern cAudioPreferences *gAudioPreferences;   // 0x00B43CD8

extern cRZString gRadioStationsFolder;   // 0x00B21A48, "Radio\\Stations\\"
extern cRZString gRegionMusicFolder;     // 0x00B21A5C, "Region\\Music\\"
extern cRZString gMayorMusicFolder;      // 0x00B21A70, "Mayor\\Music\\"

class cSC4AudioPreferencesWinProc
{
public:
	bool IsSongEnabled(const cIGZString *song);
};

// Looks for the song among those of one playlist, whose files lie in the folder and are named by the song titles.
// Leaves the results as they are if it is not there. Our name; the original has it expanded for both playlists.
__forceinline void FindSong(const cSongEntry *it, const cSongEntry *end, const cRZString &folder, const uint8_t *songFlags,
	cRZString &path, const cIGZString *song, bool &enabled, bool &found)
{
	for (int i = 0; it != end; ++it, ++i)
	{
		path = folder + cSLString(0x8a635d24, it->titleID, true);
		if (song->IsEqual(&path, false))
		{
			enabled = songFlags[i] != 0;
			found = true;
		}
	}
}

// A song in neither playlist counts as switched on.
#pragma code_seg(".text$004F2D70")
bool cSC4AudioPreferencesWinProc::IsSongEnabled(const cIGZString *song)
{
	bool enabled = true;
	bool found = false;
	cRZString path;
	cRZString dataDirectory;
	gApp->GetDataDirectory(dataDirectory, -1);
	{
		const uint8_t *songFlags = gAudioPreferences->regionSongs;
		const cSongEntry *end = gPlaylists[0].songs.end();
		cRZString folder(dataDirectory + gRadioStationsFolder + gRegionMusicFolder);
		FindSong(gPlaylists[0].songs.begin(), end, folder, songFlags, path, song, enabled, found);
	}
	if (!found)
	{
		const uint8_t *songFlags = gAudioPreferences->mayorSongs;
		cRZString folder(dataDirectory + gRadioStationsFolder + gMayorMusicFolder);
		const cSongEntry *end = gPlaylists[1].songs.end();
		FindSong(gPlaylists[1].songs.begin(), end, folder, songFlags, path, song, enabled, found);
	}
	return enabled;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
