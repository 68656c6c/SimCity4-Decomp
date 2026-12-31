// flags: o1
// cGZFileSystem (the Mac symbols name it; cIGZFileSystem, service 0x2073215D,
// vtables 0x00AC5190 / 0x00AC5178 / 0x00AC5120). A system service that also
// implements cIGZFileSystem at +0x1C. The cIGZFileSystem methods are compiled
// with `this` = that +0x1C sub-object (no adjustor thunks), so they are
// members of a view class (cFSView) that holds the interface data; the
// service's own methods are in cGZFileSystem.
#include <windows.h>
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cIGZFileSystem.h"
#include "cIGZSystemService.h"
#include "cGZFileSystem.h"
#include "cRZIniFile.h"

bool __cdecl RZMakeFullPath(cRZString *out, const cRZString *path, const char *base);   // 0x00919738

#pragma code_seg(".text$00890A32")
const char *cGZFileSystem::DataDirectory()
{
	if (!dataDone)
	{
		cRZString base(AppDirectory());
		cRZString path(base + cRZString(AppName()) + ".ini");
		cRZIniFile ini(path);
		ini.ReadEntry("Directories", "Data", dataDir);
		if (dataDir.empty())
			dataDir = base;
		else
			RZMakeFullPath(&dataDir, &dataDir, (const char *)&base);
		dataDone = true;
	}
	return dataDir.std::string::c_str();
}
#pragma code_seg()
