// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

extern const char *kLibraryExtension_00451A10;          // 0x00B07ED8, "." plus the platform's suffix
void GetDefaultLibraryDirectory_00451A10(cRZString &path);   // 0x00913DA6

class cSC4App_00451A10
{
public:
#define SLOT(n) virtual void vfn_##n();
#define SLOT4_00451A10(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
	SLOT4_00451A10(0x0) SLOT4_00451A10(0x1) SLOT4_00451A10(0x2) SLOT4_00451A10(0x3) SLOT4_00451A10(0x4) SLOT4_00451A10(0x5) SLOT4_00451A10(0x6) SLOT4_00451A10(0x7) SLOT4_00451A10(0x8)
	SLOT4_00451A10(0x9) SLOT4_00451A10(0xa) SLOT4_00451A10(0xb) SLOT4_00451A10(0xc) SLOT4_00451A10(0xd) SLOT4_00451A10(0xe) SLOT4_00451A10(0xf) SLOT4_00451A10(0x10)
#undef SLOT4
#undef SLOT
	virtual bool AddDynamicLibraryByPath_00451A10(const cRZString &path, uint32_t flags);   // +0x110
	bool AddDynamicLibraryByName(cIGZString *name, cRZString *directory, uint32_t flags);
};
#pragma code_seg(".text$00451A10")
bool cSC4App_00451A10::AddDynamicLibraryByName(cIGZString *name, cRZString *directory, uint32_t flags)
{
	cRZString path;
	if (directory)
		path = *directory;
	else
		GetDefaultLibraryDirectory_00451A10(path);

	cRZString file(*name);
	file.MakeLower();
	if (file.find(kLibraryExtension_00451A10) == file.size() - strlen(kLibraryExtension_00451A10))
		static_cast<cIGZString &>(file) = *name;
	else
	{
		static_cast<cIGZString &>(file) = *name;
		file += kLibraryExtension_00451A10;
	}
	cRZString fullPath_00451A10(path + file);
	return AddDynamicLibraryByPath_00451A10(fullPath_00451A10, flags);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
