// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "cSC4App.h"

extern const char *kLibraryExtension_00451A10;          // 0x00B07ED8, "." plus the platform's suffix
void GetDefaultLibraryDirectory_00451A10(cRZString &path);   // 0x00913DA6

#pragma code_seg(".text$00451A10")
bool cSC4App::AddDynamicLibraryByName(const cIGZString &name, cRZString *directory, bool ignoreSettings)
{
	cRZString path;
	if (directory)
		path = *directory;
	else
		GetDefaultLibraryDirectory_00451A10(path);

	cRZString file(name);
	file.MakeLower();
	if (file.find(kLibraryExtension_00451A10) == file.size() - strlen(kLibraryExtension_00451A10))
		static_cast<cIGZString &>(file) = name;
	else
	{
		static_cast<cIGZString &>(file) = name;
		file += kLibraryExtension_00451A10;
	}
	cRZString fullPath(path + file);
	return AddDynamicLibraryByPath(fullPath, ignoreSettings);
}
#pragma code_seg()
