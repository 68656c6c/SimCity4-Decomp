// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"

struct cGZPersistResourceKey
{
	cGZPersistResourceKey(uint32_t group_, uint32_t instance_) : type(0x2026960b), group(group_), instance(instance_) {}
	uint32_t type, group, instance;
};
class cSLString_004F27A0 : public cRZString
{
public:
	cSLString_004F27A0(uint32_t group, uint32_t instance, int load);   // 0x603580
	virtual ~cSLString_004F27A0() {}
	cGZPersistResourceKey key;
};
class cRZDirectory_004F27A0
{
public:
	cRZDirectory_004F27A0(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);
	~cRZDirectory_004F27A0();
	bool ChangeDirectory(const cRZString &path, bool readDirEntriesImmediately);
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);
	bool ReadDirectoryFileEntriesIntoStringList(std::list<cRZString> &list);
	char pad_0x00[0x34];
};
struct sMusicTrack_004F27A0 { uint32_t field_0x00; uint32_t nameId; uint32_t field_0x08; uint32_t field_0x0c; };
struct sMusicStation_004F27A0
{
	int field_0x00;
	int field_0x04;
	std::vector<sMusicTrack_004F27A0> tracks;   // +0x08
	int field_0x14;
	int field_0x18;
	cRZString directory;               // +0x1c
};
extern sMusicStation_004F27A0 DAT_00b21a88_004F27A0[2];
extern const char *DAT_00b09878_004F27A0;       // "*.mp3,*.wav,*.xa,*.m3u,*.pls,*.lnk"

#pragma code_seg(".text$004F27A0")
static __declspec(noinline) void ListMusicFiles_004F27A0(const cRZString &directory, std::list<cRZString> &files)
{
	cRZDirectory_004F27A0 reader_004F27A0(cRZString(), false, false, false);
	cRZString patterns(DAT_00b09878_004F27A0);
	cRZString pattern;
	bool more;
	do
	{
		more = patterns.SplitTokenDelimited(',', pattern);
		reader_004F27A0.ChangeDirectory(directory, false);
		reader_004F27A0.SetNewDirectoryEntryFilter(pattern, false);
		reader_004F27A0.ReadDirectoryFileEntriesIntoStringList(files);
	} while (more);
	for (std::list<cRZString>::iterator it = files.begin(); it != files.end(); ++it)
		it->MakeLower();
}

inline sMusicStation_004F27A0 *GetStation_004F27A0(int index)
{
	if (index >= 0 && index < 2)
		return &DAT_00b21a88_004F27A0[index];
	return 0;
}

#pragma code_seg(".text$004F31C0")
bool __fastcall HasUnlistedMusicFiles_004F27A0(int stationIndex)
{
	bool found = false;
	sMusicStation_004F27A0 *station = 0;
	if (stationIndex >= 0 && stationIndex < 2)
		station = &DAT_00b21a88_004F27A0[stationIndex];
	if (station)
	{
		std::list<cRZString> trackNames;
		std::list<cRZString> files;
		cRZString name;
		for (std::vector<sMusicTrack_004F27A0>::iterator track = station->tracks.begin(), end = station->tracks.end(); track != end; ++track)
		{
			name = cSLString_004F27A0(0x8a635d24, track->nameId, 1);
			name.MakeLower();
			trackNames.push_back(name);
		}
		ListMusicFiles_004F27A0(station->directory, files);
		for (std::list<cRZString>::iterator file = files.begin(); file != files.end(); ++file)
		{
			if (trackNames.end() == std::find(trackNames.begin(), trackNames.end(), *file))
			{
				found = true;
				break;
			}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
