#include "cIGZString.h"
//@@block 005C7E50
// @place 005C7E50 ??$__copy_backward@PAVcRZString_c7e@@PAV1@H@_STL@@YAPAVcRZString_c7e@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
typedef unsigned int uint32_t;
#include <string>
#include <string.h>

// --- cRZString_c7e (work/w2_rzstring_v5.h)
class cRZString_c7e : public cIGZString, public std::string
{
public:
	cRZString_c7e() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString_c7e(const cRZString_c7e &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString_c7e(const char *src) : std::string(src), refCount(0) {}
	cRZString_c7e(const char *src, uint32_t length) : std::string(src, src + length), refCount(0) {}
	cRZString_c7e(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	cRZString_c7e(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString_c7e(const std::string &src);
	cRZString_c7e &operator=(const cRZString_c7e &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString_c7e() {}

	void MakeLower();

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
	virtual cIGZString &Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
#include <algorithm>
template cRZString_c7e *std::__copy_backward<cRZString_c7e *, cRZString_c7e *, int>(cRZString_c7e *, cRZString_c7e *, cRZString_c7e *, const std::random_access_iterator_tag &, int *);

