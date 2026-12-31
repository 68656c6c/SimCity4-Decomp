// flags: o1
// cGZFileSystem::ValidateCDPath (vtable 0x00AC5190 slot 14): checks the CD
// drive found by FindCDDrive_00890FC4 and fills the CD app/data/plug-in paths, from
// Maxis.ini_00890FC4 on the CD or by searching the drive for the application file.
// Declarations as GZFileSystem.cpp; the std::string constructor of cRZString
// is inline here (the original drops the destructor's vptr store on the
// temporaries built with it).
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZFile.h"
#include "cIGZFramework.h"
#include "cIGZSystemService.h"
#include "cIGZApp.h"
#include "cGZFileSystem.h"
#include "cRZIniFile.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

bool __cdecl RZPathDirectory_00890FC4(const cIGZString &path, cIGZString &out);   // 0x0091A847
bool RZGetVolumeName_00890FC4(const cIGZString &path, cIGZString &label);   // 0x00918E00

class cRZDirectory_00890FC4
{
public:
	cRZDirectory_00890FC4(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory_00890FC4();   // 0x0091B2F7
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);   // 0x0091BCD7
	// adds the full paths of the matching entries under path to out
	bool FindMatchingEntries(const cRZString *path, std::list<cRZString> *out, bool recurse);   // 0x0091BD88
protected:
	char data[0x34];
};

#pragma code_seg(".text$00890FC4")
bool cGZFileSystem::ValidateCDPath()
{
	if (cdDrive.empty())
		return false;
	if (useCDIni)
	{
		cRZString iniPath_00890FC4(cdDrive + "Maxis.ini");
		if (cRZFile::FileExists(iniPath_00890FC4))
		{
			cRZString section(RZGetFramework()->Application()->ModuleName());
			cRZString value;
			if (!section.empty())
			{
				cRZIniFile ini_00890FC4(iniPath_00890FC4);
				if (ini_00890FC4.ReadEntry(section, "App", value))
					cdAppDir = cdDrive + value;
				if (ini_00890FC4.ReadEntry(section, "Data", value))
					cdDataDir = cdDrive + value;
				if (ini_00890FC4.ReadEntry(section, "PlugIn", value))
					cdPlugDir = cdDrive + value;
				return true;
			}
		}
	}
	else if (recursiveCD)
	{
		cRZDirectory_00890FC4 dir(cdDrive, false, false, false);
		if (expCDName.size() != 0 || expCDApp.size() != 0)
		{
			bool ok = true;
			cRZString volume;
			if (expCDName.size() != 0 && (!RZGetVolumeName_00890FC4(cdDrive, volume) || _stricmp(volume.ToChar(), expCDName.ToChar()) != 0))
				ok = false;
			else if (expCDApp.size() != 0)
			{
				cRZString appPath_00890FC4(cdDrive + expCDApp);
				if (cRZFile::FileExists(appPath_00890FC4))
				{
					RZPathDirectory_00890FC4(appPath_00890FC4, cdAppDir);
					cdDataDir = cdAppDir;
					cdPlugDir = cdAppDir;
				}
				else
					ok = false;
			}
			return ok;
		}
		else
		{
			cRZString appFile_00890FC4(appName + appExt);
			std::list<cRZString> found;
			dir.SetNewDirectoryEntryFilter(appFile_00890FC4, false);
			if (dir.FindMatchingEntries(&cdDrive, &found, true) && !found.empty())
			{
				RZPathDirectory_00890FC4(found.front(), cdAppDir);
				cdDataDir = DataDirectory();
				cdPlugDir = PlugInDirectory();
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
