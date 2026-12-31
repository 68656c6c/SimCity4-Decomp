#include <string>
#include "gzcom.h"
#include "cRZString.h"

typedef void *HKEY_005FAB10;
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA_005FAB10(HKEY_005FAB10, const char *, unsigned long, unsigned long, HKEY_005FAB10 *);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA_005FAB10(HKEY_005FAB10, const char *, unsigned long *, unsigned long *, unsigned char *, unsigned long *);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey_005FAB10(HKEY_005FAB10);

typedef void *HKEY_005FAB10;
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA_005FAB10(HKEY_005FAB10 key, const char *subKey, unsigned long options, unsigned long access, HKEY_005FAB10 *result);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA_005FAB10(HKEY_005FAB10 key, const char *valueName, unsigned long *reserved, unsigned long *type, unsigned char *data, unsigned long *dataSize);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey_005FAB10(HKEY_005FAB10 key);

// Reads the registry value named by a full path ("HKEY_LOCAL_MACHINE\...\ValueName") as text.
#pragma code_seg(".text$005FAB10")
bool ReadRegistryValue_005FAB10(cRZString *fullPath, cRZString *out)
{
	bool result = false;
	HKEY_005FAB10 key = 0;
	cRZString rootName;
	cRZString path;
	cRZString valueName;
	path = *fullPath;
	uint32_t pos = path.find('\\');
	if (pos < path.size())
	{
		rootName.assign(path, 0, pos);
		path.erase(0, pos + 1);
		pos = path.rfind('\\');
		uint32_t size = path.size();
		if (pos < size)
		{
			valueName.assign(path, pos + 1, size - pos - 1);
			path.erase(pos, size - pos);
			HKEY_005FAB10 root;
			if (rootName == "HKEY_CLASSES_ROOT")
				root = (HKEY_005FAB10)0x80000000;
			else if (rootName == "HKEY_CURRENT_USER")
				root = (HKEY_005FAB10)0x80000001;
			else if (rootName == "HKEY_LOCAL_MACHINE")
				root = (HKEY_005FAB10)0x80000002;
			else if (rootName == "HKEY_USERS")
				root = (HKEY_005FAB10)0x80000003;
			else if (rootName == "HKEY_CURRENT_CONFIG")
				root = (HKEY_005FAB10)0x80000005;
			else
				goto done;
			if (RegOpenKeyExA_005FAB10(root, path.c_str(), 0, 1, &key) == 0)
			{
				unsigned long type;
				if (RegQueryValueExA_005FAB10(key, valueName.c_str(), 0, &type, 0, 0) == 0)
				{
					if (type == 4)
					{
						unsigned long number;
						unsigned long dataSize = 4;
						if (RegQueryValueExA_005FAB10(key, valueName.c_str(), 0, &type, (unsigned char *)&number, &dataSize) == 0)
						{
							out->Sprintf("%u", number);
							result = true;
						}
					}
					else if (type == 1)
					{
						unsigned char text[0x401];   // 0x404 bytes of frame, 0x400 of them offered to the call
						unsigned long dataSize = 0x400;
						if (RegQueryValueExA_005FAB10(key, valueName.c_str(), 0, &type, text, &dataSize) == 0)
						{
							out->assign((const char *)text, (const char *)text + dataSize - 1);
							result = true;
						}
					}
				}
				RegCloseKey_005FAB10(key);
			}
		}
	}
done:
	return result;
}
#pragma code_seg()
// @place 0044ED40 ?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@ABV12@II@Z
