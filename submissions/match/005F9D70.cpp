#include <string>
#include "cRZString.h"

#include <string.h>
#pragma intrinsic(strlen)

class IMalloc_005F9D70
{
public:
	virtual long __stdcall QueryInterface();
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
	virtual void __stdcall Alloc();
	virtual void __stdcall Realloc();
	virtual void __stdcall Free(void *memory);
};

extern "C" __declspec(dllimport) long __stdcall SHGetSpecialFolderLocation(void *window, int folder, void **idList);
extern "C" __declspec(dllimport) int __stdcall SHGetPathFromIDListA(void *idList, char *path);
extern "C" __declspec(dllimport) long __stdcall SHGetMalloc(IMalloc_005F9D70 **malloc);

void ClearPath_005F9D70(cIGZString &path);                                                     // 0x00602230
void ConvertPath_005F9D70(const char *source, int length, int maxLength, cIGZString &path);    // 0x00911358
bool DirectoryExists_005F9D70(const cRZString &path);                                          // 0x0091B6CA
bool CreateDirectory_005F9D70(const cRZString &path);                                          // 0x0091B738

extern const char *kUserDirectoryName_005F9D70;   // 0x00B0A9C4

#pragma code_seg(".text$005F9D70")
void SC4GetUserDataDirectory_005F9D70(cIGZString &path, bool create)
{
	ClearPath_005F9D70(path);
	{
		IMalloc_005F9D70 *shellMalloc = 0;
		void *idList = 0;
		if (SHGetSpecialFolderLocation(0, 5, &idList) == 0)
		{
			char buffer[260];
			if (SHGetPathFromIDListA(idList, buffer))
			{
				if (buffer[0])
				{
					ConvertPath_005F9D70(buffer, strlen(buffer), -1, path);
					if (path.Data()[path.Strlen() - 1] != '\\')
						path.Append("\\", 1);
				}
			}
			if (SHGetMalloc(&shellMalloc) == 0)
			{
				shellMalloc->Free(idList);
				shellMalloc->Release();
			}
		}
	}

	if (path.Strlen())
	{
		path.Append(kUserDirectoryName_005F9D70, strlen(kUserDirectoryName_005F9D70));
		path.Append("\\", 1);
		if (create)
		{
			if (!DirectoryExists_005F9D70(path))
			{
				if (!CreateDirectory_005F9D70(path))
					ClearPath_005F9D70(path);
			}
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_005F9D70_MU.cpp
// replaces-volatile: real cRZString temporaries made from the interface string
