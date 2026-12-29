// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio_008D66C9, cRZDiskRadioStation_008D66C9, cGZPlayList_008D66C9).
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
	void Trim_008D66C9();     // 0x0090E8A6
	const char *ToCharCall_008D66C9() const;   // 0x009D7E63 (ToChar's code, called directly)
	uint32_t StrlenCall_008D66C9() const;      // 0x0090E4B6 (Strlen's code, called directly)
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	bool EndsWith_008D66C9(const char *suffix, uint32_t length);     // 0x0090E478
	void FromCharCall_008D66C9(const char *src, uint32_t length);    // 0x0090F430
	cRZString SplitToken(const char *delimiters);           // 0x0090E98C
	cRZString &AppendText_008D66C9(const char *text);                // 0x00410F00 (std::string::append(const char *))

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

// one playlist entry (Mac: cGZPlayListEntry_008D66C9): title, path, length
class cGZPlayListEntry_008D66C9
{
public:
	cGZPlayListEntry_008D66C9(const cGZPlayListEntry_008D66C9 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D66C9(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry_008D66C9 &operator=(const cGZPlayListEntry_008D66C9 &o);               // 0x008D50DB
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList_008D66C9::_FindNotOneOf ...)
class cGZPlayList_008D66C9
{
public:
	cGZPlayList_008D66C9();    // 0x008D569F
	~cGZPlayList_008D66C9();   // 0x008D56C8
	bool ParseExtM3UFormat_008D66C9();   // 0x008D64E3
	bool ParseM3UFormat();      // 0x008D66C9
	bool ParsePLSFormat_008D66C9();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf_008D66C9(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf_008D66C9(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment_008D66C9(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment_008D66C9(cRZString &s);                                   // 0x008D60C4
	bool IsSpec_008D66C9(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment_008D66C9(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine_008D66C9(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath_008D66C9(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry_008D66C9> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};


void RZPathFileName_008D66C9(cRZString *path, cRZString *name, int flag);   // 0x0091A93D (cdecl)

// the object at +0x40 of a disk station is its song

#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D66C9")
bool cGZPlayList_008D66C9::ParseM3UFormat()
{
    for (;;)
    {
        cRZString line;
        if (!GetLine_008D66C9(text, line))
        {
            return true;
        }
        if (line.Find(":", 0, true) == 0 && line.Find("\\\\", 0, true) == 0)
        {
            line = path + line;
        }
        cRZString title;
        RZPathFileName_008D66C9(&line, &title, 0);
        MakeAbsolutePath_008D66C9(dir, line, line);
        entries.push_back(cGZPlayListEntry_008D66C9(0, title, line));
    }
}
#pragma code_seg()
// submitted: e5-b; model claude-fable-5-2
