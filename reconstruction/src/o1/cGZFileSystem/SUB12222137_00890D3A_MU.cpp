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

void RZGetAppPath_00890D3A(char *buf, uint32_t size);   // 0x00912513
void RZSplitFileName_00890D3A(const char *path, char *drive, char *dir, char *name, char *ext);   // 0x00917BCB
bool RZIsPathSeparator_00890D3A(char c);   // 0x005F8FE0

#pragma code_seg(".text$00890D3A")
void cGZFileSystem::SplitAppPath()
{
	char drive[4];
	char dir[256];
	char ext[256];
	char name[256];
	char path[264];
	RZGetAppPath_00890D3A(path, 260);
	RZSplitFileName_00890D3A(path, drive, dir, name, ext);
	appDrive = drive;
	if (!RZIsPathSeparator_00890D3A(appDrive[appDrive.size() - 1]))
		appDrive.push_back(0x5c);
	appDir = cRZString(drive) + dir;
	appName = name;
	appExt = ext;
	appSplit = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
