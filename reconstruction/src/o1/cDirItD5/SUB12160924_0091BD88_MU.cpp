// flags: o1
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

#include <list>
#include <windows.h>
#include <direct.h>
#include "cRZString.h"
bool RZIsPathSeparator_0091BD88(int c);   // 0x005F8FE0
extern int gDepthD5_0091BD88;   // 0x00B62914
extern const char *gRZAllEntriesPattern_0091BD88;   // 0x00B169A0
typedef std::list<cRZString> tFileListD5_0091BD88;

typedef BOOL (WINAPI *CreateDirectoryWFnD5)(LPCWSTR, LPSECURITY_ATTRIBUTES);
typedef BOOL (WINAPI *RemoveDirectoryWFnD5)(LPCWSTR);

struct cSinkD5_0091BD88
{
	void Add(const cRZString &s);   // 0x004580E0
};

class cDirItD5_0091BD88
{
public:
	cDirItD5_0091BD88(const cRZString &path, int a, int b, int c);   // 0x0091BD31
	~cDirItD5_0091BD88();   // 0x0091B2F7
	void Open(const cRZString &path, int flag);   // 0x0091BCAD
	bool ReadSpecific_0091BD88(tFileListD5_0091BD88 &out, int kinds);   // 0x0091B36E
	bool ReadDirs_0091BD88(tFileListD5_0091BD88 &out, int kinds);   // 0x0091B9D5
	bool Enumerate(const cRZString *path, cSinkD5_0091BD88 *out, bool flag);   // 0x0091BD88
	char pad[0x1c];
	cRZString pattern;
};

#pragma code_seg(".text$0091BD88")
bool cDirItD5_0091BD88::Enumerate(const cRZString *path, cSinkD5_0091BD88 *out, bool recurse)
{
	tFileListD5_0091BD88 dirs;
	tFileListD5_0091BD88 files;
	cRZString full;
	cRZString saved;
	full.reserve(0x104);
	gDepthD5_0091BD88++;
	Open(*path, 1);
	if (recurse || gDepthD5_0091BD88 > 1)
	{
		ReadSpecific_0091BD88(files, 8);
		for (tFileListD5_0091BD88::iterator it = files.begin(); it != files.end(); )
		{
			cRZString s(*path, 0, (uint32_t)-1);
			if (s.size() == 0 || !RZIsPathSeparator_0091BD88(s[s.size() - 1]))
				s.push_back('\\');
			s.append(*it);
			out->Add(s);
			++it;
		}
	}
	saved = pattern;
	pattern = gRZAllEntriesPattern_0091BD88;
	ReadDirs_0091BD88(dirs, 0);
	pattern = saved;
	for (tFileListD5_0091BD88::iterator it = dirs.begin(); it != dirs.end(); ++it)
	{
		full = *path + *it;
		full.push_back('\\');
		Enumerate(&full, out, recurse);
	}
	gDepthD5_0091BD88--;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
