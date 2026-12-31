// flags: o1
// cGZPlayList: the readers of the radio's playlist files (Open, extended .m3u).
#include <string.h>
#include <string>
#include <vector>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZFile.h"
#include "cGZPlayList.h"

bool RZPathAbsolute_008D64E3(const cIGZString &src, cRZString *dst);   // 0x0091AA3B (cdecl)
void RZPathDirectory_008D64E3(cRZString *path, cRZString *dir);        // 0x0091A847 (cdecl)

#pragma code_seg(".text$008D64E3")
bool cGZPlayList::ParseExtM3UFormat()
{
	for (;;)
	{
		cRZString line;
		if (!GetLine(text, line))
			return true;
		if (!line.BeginsWith("#EXTINF:", 8))
			return false;
		cRZString a(line.SplitToken(":"));
		cRZString b(line.SplitToken(","));
		int len = atoi(b.ToChar());
		cRZString name;
		if (!GetLine(text, name))
			return false;
		MakeAbsolutePath(dir, name, name);
		entries.push_back(cGZPlayListEntry(len, line, name));
	}
}

#pragma code_seg(".text$008D6B22")
bool cGZPlayList::Open(const cIGZString &file)
{
	if (!RZPathAbsolute_008D64E3(file, &path))
		static_cast<cIGZString &>(path) = file;
	RZPathDirectory_008D64E3(&path, &dir);
	cRZFile f(file);
	if (!f.Open(1, 2, 1))
		return false;
	int32_t size = f.Length();
	text.Resize(size);
	char *buf = new char[size];
	bool ok = f.Read(buf, size);
	f.Close();
	if (!ok)
		return false;
	for (uint32_t i = 0; i < (uint32_t)(size - 1); ++i)
		if (buf[i] == 0)
			buf[i] = ' ';
	text.Strncpy(buf, size);
	delete[] buf;
	cRZString whole(text);
	cRZString line;
	GetLine(text, line);
	if (line == cRZString("#EXTM3U"))
		return ParseExtM3UFormat();
	if (line == cRZString("[playlist]"))
		return ParsePLSFormat();
	text = whole;
	return ParseM3UFormat();
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
