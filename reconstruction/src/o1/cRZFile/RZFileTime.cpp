// flags: o1
// File time, temp path, volume name, wildcard string match.
#include <windows.h>
#include <sys/stat.h>
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "cRZString.h"

class cRZStringToCharCode
{
public:
	const char *ToCharCode() const;
};
inline const char *RZToChar(const cRZString &s)
{
	return reinterpret_cast<const cRZStringToCharCode *>(&s)->ToCharCode();
}

void RZConvertToSystemEncoding(const cIGZString &src, cRZString *dest, int32_t length);            // 0x0091152F
bool RZWildcardMatch(const char *name, const char *pattern);          // 0x00918103

typedef DWORD (WINAPI *GetTempPathWFn)(DWORD, LPWSTR);
typedef DWORD (WINAPI *GetLongPathNameWFn)(LPCWSTR, LPWSTR, DWORD);
typedef DWORD (WINAPI *GetLongPathNameAFn)(LPCSTR, LPSTR, DWORD);

// (kind 1: creation time, 2: modification time, 3: access time; 0 if the file is missing)
#pragma code_seg(".text$00918CB1")
int RZGetFileTime(const cRZString &path, int kind)
{
	cRZString native;
	RZConvertToSystemEncoding(path, &native, -1);
	struct _stat st;
	if (_stat(native.c_str(), &st) == 0)
	{
		int t;
		if (kind == 1)
			t = st.st_ctime;
		else if (kind == 2)
			t = st.st_mtime;
		else if (kind == 3)
			t = st.st_atime;
		else
			return 0;
		return t;
	}
	return 0;
}

#pragma code_seg(".text$00918EE2")
bool RZWildcardMatchStrings(const cRZString &name, const cRZString &pattern, bool caseSensitive)
{
	cRZString a(name, 0, (uint32_t)-1);
	cRZString b(pattern, 0, (uint32_t)-1);
	if (!caseSensitive)
	{
		a.MakeLower();
		b.MakeLower();
	}
	bool result = RZWildcardMatch(reinterpret_cast<const cRZStringToCharCode *>(&a)->ToCharCode(), reinterpret_cast<const cRZStringToCharCode *>(&b)->ToCharCode());
	return result;
}
#pragma code_seg()
