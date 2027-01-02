#include "cSC4WinSnapshotAlbum.h"

void RZSplitPath_007B9280(const char *path, char *drive, char *directory, char *name, char *extension);   // 0x00917BCB
extern const char *DAT_00b0dbec_007B9280;   // extension of the files with a description

#pragma code_seg(".text$007B9280")
void cSC4WinSnapshotAlbum::get_path_for_description_file(const cRZString &path, cRZString &descriptionPath)
{
	char drive[260], name[260], directory[260], extension[260];
	RZSplitPath_007B9280(path.c_str(), drive, directory, name, extension);
	descriptionPath = cRZString(drive);
	descriptionPath += directory;
	descriptionPath += name;
	descriptionPath += DAT_00b0dbec_007B9280;
}
#pragma code_seg()
