#include <stdlib.h>
#include "cSC4WinSnapshotAlbum.h"

extern const char *DAT_00b0dbe4;   // extension of the files with information about the city

#pragma code_seg(".text$007B9140")
void cSC4WinSnapshotAlbum::get_path_for_info_file(const cRZString &path, cRZString &infoPath)
{
	char drive[260], directory[260], name[260], extension[260];
	_splitpath(path.c_str(), drive, directory, name, extension);
	infoPath = cRZString(drive);
	infoPath += directory;
	infoPath += name;
	infoPath += DAT_00b0dbe4;
}
