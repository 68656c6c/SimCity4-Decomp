// flags: o1
// Path string helpers over cRZString.
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "cRZString.h"

bool RZIsFullPath(const char *path);                                                        // 0x00918080
char *RZFullPath(char *dest, const char *path, int maxLength);                              // 0x009185C4
char *RZJoinPath(char *dest, const char *path, int maxLength, const char *base);            // 0x00917E7C
void RZSplitFileName(const char *path, char *drive, char *dir, char *name, char *ext);      // 0x00917BCB

#pragma code_seg(".text$009186E7")
bool RZIsFullPathString(const cRZString *path)
{
	return RZIsFullPath(path->c_str());
}

#pragma code_seg(".text$009194A0")
void RZSplitPathString(const cRZString *path, cRZString *drive, cRZString *dir, cRZString *name, cRZString *ext)
{
	char dirBuf[0x100];
	char nameBuf[0x100];
	char extBuf[0x100];
	RZSplitFileName(path->c_str(), (char *)&path, dirBuf, nameBuf, extBuf);
	if (drive)
	{
		cRZString tmp((char *)&path);
		*drive = tmp;
	}
	if (dir)
	{
		cRZString tmp(dirBuf);
		*dir = tmp;
	}
	if (name)
	{
		cRZString tmp(nameBuf);
		*name = tmp;
	}
	if (ext)
	{
		cRZString tmp(extBuf);
		*ext = tmp;
	}
}

#pragma code_seg(".text$00919672")
bool RZGetFullPath(cRZString *out, const cRZString *path)
{
	char buf[0x209];
	if (RZFullPath(buf, path->c_str(), 0x208))
	{
		cRZString tmp(buf);
		*out = tmp;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009196CC")
bool RZCombinePaths(cRZString *out, const cRZString *path, const cRZString *base)
{
	char buf[0x209];
	if (RZJoinPath(buf, path->c_str(), 0x208, base ? base->c_str() : ""))
	{
		cRZString tmp(buf);
		*out = tmp;
		return true;
	}
	return false;
}

#pragma code_seg(".text$00919738")
bool RZMakeFullPath(cRZString *out, const cRZString *path, const cRZString *base)
{
	if (RZIsFullPathString(path))
	{
		*out = *path;
		return true;
	}
	if (base)
		return RZCombinePaths(out, path, base);
	return RZGetFullPath(out, path);
}

#pragma code_seg()
