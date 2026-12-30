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

void RZConvertFromSystemEncoding(cRZString *src, int32_t length, cIGZString *dest);                // 0x00911466
bool RZGetFileDrive(const cIGZString &path, cIGZString &driveOut);   // 0x009184C2

typedef DWORD (WINAPI *GetTempPathWFn)(DWORD, LPWSTR);
typedef DWORD (WINAPI *GetLongPathNameWFn)(LPCWSTR, LPWSTR, DWORD);
typedef DWORD (WINAPI *GetLongPathNameAFn)(LPCSTR, LPSTR, DWORD);

// (kind 1: creation time, 2: modification time, 3: access time; 0 if the file is missing)
#pragma code_seg(".text$00918E00")
bool RZGetVolumeName(const cIGZString &path, cIGZString &label)
{
	cRZString drive;
	if (RZGetFileDrive(path, drive))
	{
		char name[0x108];
		char fsName[0x108];
		DWORD flags, maxComponent, serial;
		if (GetVolumeInformationA(drive.c_str(), name, 0x104, &serial, &maxComponent, &flags, fsName, 0x104))
		{
			cRZString tmp(name);
			RZConvertFromSystemEncoding(&tmp, -1, &label);
			return true;
		}
	}
	return false;
}

#pragma code_seg()
