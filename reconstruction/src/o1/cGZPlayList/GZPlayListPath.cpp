// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio, cRZDiskRadioStation, cGZPlayList).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cIGZString.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src);   // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();
	void Trim();     // 0x0090E8A6
	const char *ToCharCall() const;   // 0x009D7E63 (ToChar's code, called directly)
	uint32_t StrlenCall() const;      // 0x0090E4B6 (Strlen's code, called directly)
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	bool EndsWith(const char *suffix, uint32_t length);     // 0x0090E478
	void FromCharCall(const char *src, uint32_t length);    // 0x0090F430
	cRZString SplitToken(const char *delimiters);           // 0x0090E98C
	cRZString &AppendText(const char *text);                // 0x00410F00 (std::string::append(const char *))

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

void RZConvertFromSystemEncoding(cRZString *src, int32_t length, cRZString *dest);   // 0x00911466

// one playlist entry (Mac: cGZPlayListEntry): title, path, length
class cGZPlayListEntry
{
public:
	cGZPlayListEntry(const cGZPlayListEntry &o);                          // 0x008D3C38
	cGZPlayListEntry(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry &operator=(const cGZPlayListEntry &o);               // 0x008D50DB
	~cGZPlayListEntry();                                                  // 0x0091C947
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList::_FindNotOneOf ...)
class cGZPlayList
{
public:
	cGZPlayList();    // 0x008D569F
	~cGZPlayList();   // 0x008D56C8
	bool ParseExtM3UFormat();   // 0x008D64E3
	bool ParseM3UFormat();      // 0x008D66C9
	bool ParsePLSFormat();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment(cRZString &s);                                   // 0x008D60C4
	bool IsSpec(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};


// the object at +0x40 of a disk station is its song
#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D5F5B")
bool cGZPlayList::FindNotOneOf(cRZString &s, cRZString &set, uint32_t *pos)
{
	uint32_t n1 = s.Strlen();
	uint32_t n2 = set.Strlen();
	*pos = 0;
	if (n1 > 0)
	{
		do
		{
			char c = s.Data()[*pos];
			bool found = false;
			for (uint32_t j = 0; j < n2; ++j)
				if (c == set.Data()[j])
					found = true;
			if (!found)
				return true;
			++*pos;
		} while (*pos < n1);
	}
	return false;
}

#pragma code_seg(".text$008D5FDC")
bool cGZPlayList::FindOneOf(cRZString &s, cRZString &set, uint32_t *pos)
{
	uint32_t n1 = s.Strlen();
	uint32_t n2 = set.Strlen();
	*pos = 0;
	while (*pos < n1)
	{
		char c = s.Data()[*pos];
		for (uint32_t j = 0; j < n2; ++j)
			if (c == set.Data()[j])
				return true;
		++*pos;
	}
	return false;
}

#pragma code_seg(".text$008D6056")
bool cGZPlayList::GrabSegment(cRZString &s, cRZString &out, uint32_t start)
{
	const char *p = s.ToChar();
	const char *end = p + s.Strlen();
	if (p && end && start <= s.Strlen())
	{
		const char *q = p + start;
		while (q < end && *q != '\\')
			++q;
		uint32_t len = q - p + 1;
		out.FromCharCall(s.ToChar(), len);
		s.Erase(0, len);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008D60C4")
bool cGZPlayList::StripEndSegment(cRZString &s)
{
	if (s.EndsWith("\\", 1))
		s.Resize(s.Strlen() - 1);
	const char *p = s.ToChar();
	if (!p)
		return false;
	uint32_t pos = s.RFind("\\", (uint32_t)-1, true);
	if (pos != 0 || *p == '\\')
		s.Resize(pos + 1);
	return true;
}

#pragma code_seg(".text$008D6123")
bool cGZPlayList::IsSpec(cRZString &s, cRZString &out)
{
	if (s.BeginsWith("\\", 1))
		return GrabSegment(s, out, 2);
	if (s.Strlen() > 1 && s.ToChar()[1] == ':')
		return GrabSegment(s, out, 0);
	return false;
}

#pragma code_seg(".text$008D6258")
bool cGZPlayList::GetLine(cRZString &src, cRZString &out)
{
	cRZString ws(" \t\n\r");
	cRZString eol("\n\r");
	uint32_t pos;
	if (!FindNotOneOf(src, ws, &pos))
		return false;
	if (pos)
		src.Erase(0, pos);
	if (FindOneOf(src, eol, &pos))
	{
		out = src;
		out.Resize(pos);
		src.Erase(0, pos);
	}
	else
		out = src;
	out.Trim();
	RZConvertFromSystemEncoding(&out, -1, &out);
	return true;
}

#pragma code_seg(".text$008D6352")
bool cGZPlayList::MakeAbsolutePath(cRZString &base, cRZString &rel, cRZString &out)
{
	cRZString tmp(rel);
	out = base;
	while (tmp.StrlenCall())
	{
		cRZString seg;
		if (IsSpec(tmp, seg))
			out = seg;
		else
			AddNextPathSegment(tmp, out);
	}
	return true;
}

#pragma code_seg()
