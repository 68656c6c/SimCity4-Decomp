#pragma once
// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.
#include <string.h>
#include <string>
#include "cIGZString.h"

// std::string is the first base: 0x00663AC0 builds the string, then stores the vtables of cIGZUnknown (0x00A80700), cIGZString
// (0x00A807A0) and cRZString one after the other. cl still puts the base with a vtable at +0. With the bases the other way round
// the first two stores come before the string and stay.
// Copies of functions of std::string among the game's: append(const char *) 0x00410F00, erase(position, count) 0x004425C0.
class cRZString : public std::string, public cIGZString
{
public:
	// The constructors, the destructor and operator= are inline: the program has copies of them among the game's functions
	// (addresses below), as cl leaves them when it does not expand a body from a header. The original's temporaries built from
	// const char * also drop the vtable store of the destructor, which cl does only with the body in view.
	cRZString() : refCount(0) {}   // 0x00578390
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // 0x00408BE0
	cRZString(const char *src) : std::string(src), refCount(0) {}   // 0x00408480
	cRZString(const char *src, uint32_t length) : std::string(src, length), refCount(0) {}   // 0x0044ABE0
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}   // 0x004D7ED0
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // 0x00408B90
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}   // 0x0040AE00
	virtual ~cRZString() {}   // 0x00414250
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }   // 0x00424380

	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	bool EndsWith(const char *suffix, uint32_t length);     // 0x0090E478
	void LTrim();       // 0x0090E869: blanks and tabs
	void RTrim();       // 0x0090E887
	void Trim();        // 0x0090E8A6: both ends
	void MakeLower();   // 0x0090EAC5
	void MakeUpper();   // 0x0090EB8E
	cRZString Left(uint32_t count) const;                     // 0x0090F45F
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	cRZString Right(uint32_t count) const;                    // 0x0090F4B3
	cRZString &Strcat(const char *src);                       // 0x0090EA42
	cRZString &Strncpy(const char *src, uint32_t count);      // 0x0090F430: takes at most count characters of src. The original name is not known, Strncpy is a doubtful candidate (Mac build)
	// Take the part up to the first of the delimiters out of the string.
	cRZString SplitToken(const char *delimiters);             // 0x0090E98C
	bool SplitTokenDelimited(char delimiter);                     // 0x0090E5DC: only drops it, our name
	bool SplitTokenDelimited(char delimiter, cRZString &token);   // 0x0090F335
	bool SplitTokenSeparated(char delimiter, cRZString &token);   // 0x0090F39D

	// vtable 0x00A80810. Where a name has more than one signature, the last one declared has the lowest slot.
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // slot 0, 0x0090E1D1
	virtual uint32_t AddRef();   // slot 1, 0x0094D34F
	virtual uint32_t Release();   // slot 2, 0x0090E1F3

	virtual void FromChar(const char *otherStr);   // slot 4, 0x0090F50F
	virtual void FromChar(const char *otherStr, uint32_t length);   // slot 3, 0x0090F546
	virtual const char *ToChar() const;   // slot 5, 0x009D7E63
	virtual const char *Data() const;   // slot 6, 0x009D7E63
	virtual uint32_t Strlen() const;   // slot 7, 0x0090E4B6
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;   // slot 10, 0x0090EC57
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;   // slot 9, 0x0090E242
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;   // slot 8, 0x0090ED5D
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;   // slot 12, 0x0090EE61
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;   // slot 11, 0x0090EF5B
	virtual cIGZString &operator=(const cIGZString &other);   // slot 13, 0x0090E230
	virtual void Copy(const cIGZString &src);   // slot 14, 0x0090E20A
	virtual void Resize(uint32_t newLength);   // slot 15, 0x0090F042
	virtual cIGZString &Append(const char *src, uint32_t srcLen);   // slot 17, 0x0090F053
	virtual cIGZString &Append(const cIGZString &src);   // slot 16, 0x0090F06C
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);   // slot 19, 0x0090F093
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);   // slot 18, 0x0090F0B0
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);   // slot 21, 0x0090FC13
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);   // slot 20, 0x0090FC30
	virtual cIGZString &Erase(uint32_t position, uint32_t length);   // slot 22, 0x0090E4D8
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;   // slot 24, 0x0090F0DB
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;   // slot 23, 0x0090F16C
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;   // slot 26, 0x0090F1FB
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;   // slot 25, 0x0090F28C
	virtual cIGZString &Sprintf(const char *format, ...);   // slot 27, 0x0090F574

protected:
	uint32_t refCount;
};

typedef char cRZString_has_0x14_bytes[sizeof(cRZString) == 0x14 ? 1 : -1];
