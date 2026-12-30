#include <windows.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

// Writes one string value into the registry. The path names the root key, the sub key and the value name.
// (class and function names are inferred)
#pragma code_seg(".text$005FA560")
bool SetRegistryString(const cRZString &path, const cRZString &value)
{
	HKEY root;
	if (path.find("HKEY_CLASSES_ROOT\\") == 0)
		root = HKEY_CLASSES_ROOT;
	else if (path.find("HKEY_CURRENT_USER\\") == 0)
		root = HKEY_CURRENT_USER;
	else if (path.find("HKEY_LOCAL_MACHINE\\") == 0)
		root = HKEY_LOCAL_MACHINE;
	else if (path.find("HKEY_USERS\\") == 0)
		root = HKEY_USERS;
	else if (path.find("HKEY_CURRENT_CONFIG\\") == 0)
		root = HKEY_CURRENT_CONFIG;
	else
		return false;

	uint32_t slash = path.find('\\');
	cRZString subKey(path.c_str() + slash + 1, path.size() - slash - 1);
	cRZString valueName;
	uint32_t split = subKey.rfind('\\');
	valueName.assign(subKey.c_str() + split + 1, subKey.size() - split - 1);
	subKey.resize(split);
	if (split != std::string::npos)
	{
		HKEY key = 0;
		DWORD disposition = 0;
		LONG result = RegCreateKeyExA(root, subKey.c_str(), 0, 0, 0, 0, 0, &key, &disposition);
		if (result != ERROR_SUCCESS && disposition == REG_OPENED_EXISTING_KEY)
			result = RegOpenKeyExA(root, subKey.c_str(), 0, KEY_SET_VALUE, &key);
		if (result == ERROR_SUCCESS)
		{
			RegSetValueExA(key, valueName.c_str(), 0, REG_SZ, (const BYTE *)value.c_str(), value.size() + 1);
			RegCloseKey(key);
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
