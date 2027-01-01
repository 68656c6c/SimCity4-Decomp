// flags: o1
// File time, temp path, volume name, wildcard string match.
#include <windows.h>
#include <time.h>
#include <sys/stat.h>
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "cRZString.h"

// (a string the original destroys without touching the vptr)
struct sStrP
{
	void *vp;
	std::string s;
	uint32_t rc;
	sStrP(const cIGZString &src);          // 0x0040AE00
	sStrP(const char *p);                  // 0x00408480
	sStrP &operator=(const sStrP &o);      // 0x00424380
};
__forceinline void SetP(cRZString &d, const char *p)
{
	sStrP t(p);
	*(sStrP *)&d = t;
}
__forceinline void SetP(sStrP &d, const char *p)
{
	sStrP t(p);
	d = t;
}

void RZSplitFileName(const char *path, char *drive, char *dir, char *name, char *ext);   // 0x00917BCB

#pragma code_seg(".text$0091A847")
bool __cdecl GetPathDirectory(const cIGZString &path, cIGZString &out)
{
	char drive[3] = {0};
	char dir[256] = {0};
	char name[256] = {0};
	char ext[256] = {0};
	cRZString s;
	RZSplitFileName(path.ToChar(), drive, dir, name, ext);
	SetP(s, drive);
	s.append(dir);
	out.FromChar(s.c_str(), s.size());
	return s.size() != 0;
}

#pragma code_seg(".text$0091A93D")
bool __cdecl GetPathName(const cIGZString &path, cIGZString &out, bool withExt)
{
	char drive[3] = {0};
	char dir[256] = {0};
	char name[256] = {0};
	char ext[256] = {0};
	cRZString s;
	RZSplitFileName(path.ToChar(), drive, dir, name, ext);
	SetP(s, name);
	if (withExt)
		s.append(ext);
	out.FromChar(s.c_str(), s.size());
	return s.size() != 0;
}
#pragma code_seg()
