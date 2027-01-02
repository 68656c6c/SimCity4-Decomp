// cGZGraphicSystem::CallbackDriverLoad_00990210 (Mac name): ini callback for one
// "dll, HEXID" driver entry. Splits the value at ',', parses the class id,
// registers the DLL (next to the app, or as given) with the COM directory and,
// when a driver map is passed, instantiates the driver and records it.
#include <stdio.h>
#include <string>
#include <map>
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZGraphicSystem2.h"
#include "cRZIniFileEntries.h"
#include "cRZIniFileSections.h"
#include "cIGZGDriver.h"

// (the game's copy of this template function, 0x00408AE0, is used, not a new one)
namespace _STL {
template <> string operator+<char, char_traits<char>, allocator<char> >(const string &, const string &);
}

cIGZCOM *GZCOM();   // 0x0090DDF1

bool RZFileExists_00990210(const cIGZString &path);           // 0x00919E96
void RZGetServiceE0203660String04_00990210(cRZString &out);   // 0x00913DA6 (the application directory)

typedef std::map<unsigned long, cIGZGDriver *> tDriverMap_00990210;

#pragma code_seg(".text$00990210")
void CallbackDriverLoad_00990210(const cRZString &key, const cRZString &value, tDriverMap_00990210 *drivers)
{
	cRZString spec(value);
	cRZString dllName_00990210(spec.SplitToken(","));
	unsigned long clsid = 0;
	cRZString path;
	sscanf(spec.c_str(), "%X", &clsid);
	if (!dllName_00990210.empty())
	{
		cRZString appDir;
		RZGetServiceE0203660String04_00990210(appDir);
		path = appDir + dllName_00990210;
		if (RZFileExists_00990210(path))
			GZCOM()->AddLibrary(path);
		else if (RZFileExists_00990210(dllName_00990210))
			GZCOM()->AddLibrary(dllName_00990210);
	}
	if (drivers)
	{
		cIGZGDriver *driver = 0;
		if (GZCOM()->GetClassObject(clsid, 0xA4554849, (void **)&driver))
		{
			driver->Init();
			if (driver->GetError())
			{
				driver->Shutdown();
				driver->Release();
			}
			else
				drivers->insert(drivers->end(), tDriverMap_00990210::value_type(clsid, driver));
		}
	}
}
#pragma code_seg()

typedef void (*tIniEntryCallback)(const cRZString &key, const cRZString &value, void *context);

class cIGZFile;

class cRZIniFile
{
public:
	cRZIniFile(const cRZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile();               // 0x0091CDE3

	virtual const cIGZString &GetPath() const;
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile() const;
	virtual bool SetFile(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);   // 0x0091CBB3
	virtual bool vfn_0x1C(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries(const cRZString &section, tIniEntryCallback callback, void *context);   // 0x0091D91C
	virtual bool EnumSections(tIniEntryCallback callback, void *context);
	virtual bool SectionExists(const cIGZString &section);   // 0x0091C95A
	virtual bool SetLeaveFileOpenBetweenOperations(bool value);
	virtual bool LoadSectionNames(bool create);
	virtual bool GetFileLine(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;
	bool flag18;
	bool dirty;
	cRZIniFileSections sections;
	cRZIniFileEntries entries;
	cIGZFile *file;
	bool flag38;
};

class cGZGraphicSystemBase   // TODO(layout): the system-service part
{
public:
	virtual void vfn_0x0();
	char pad_0x4[0x1c];
};

class cGZGraphicSystem : public cGZGraphicSystemBase, public cIGZGraphicSystem2
{
public:
	bool LoadAllDrivers();

	char pad_0x24[0x78 - 0x24];   // TODO(layout)
	tDriverMap_00990210 drivers;           // +0x78
	uint32_t currentDriverID;     // +0x84
	cRZString iniPath;            // +0x88
};

// cGZGraphicSystem::LoadAllDrivers (Mac name): reads GZGraphic2.ini (next to the application unless a path is
// set), loads the drivers listed in "Graphics Drivers" (or the three built-in ones) and selects the current
// driver: the one stored, else "Current Graphics Driver"/"Driver" (hex id, default D3D7), else software.
#pragma code_seg(".text$009904D0")
bool cGZGraphicSystem::LoadAllDrivers()
{
	if (iniPath.empty() || !RZFileExists_00990210(iniPath))
	{
		RZGetServiceE0203660String04_00990210(iniPath);
		iniPath.append("GZGraphic2.ini");
	}
	cRZIniFile ini(iniPath);

	if (ini.SectionExists(cRZString("Graphics Drivers")))
		ini.EnumEntries(cRZString("Graphics Drivers"), (tIniEntryCallback)CallbackDriverLoad_00990210, &drivers);
	else
	{
		CallbackDriverLoad_00990210("OpenGL", "SimGLRef.dll,  C4554841", &drivers);
		CallbackDriverLoad_00990210("Software", "SimGLSoft.dll, 7ACA35C6", &drivers);
		CallbackDriverLoad_00990210("D3D7", "SimGLDx7.dll,  BADB6906", &drivers);
	}

	cIGZGDriver *driver = 0;
	if (currentDriverID)
		driver = GetGDriverByID(currentDriverID);
	if (!driver)
	{
		currentDriverID = 0xBADB6906;
		cRZString value;
		if (ini.SectionExists(cRZString("Current Graphics Driver")) &&
		    ini.ReadEntry(cRZString("Current Graphics Driver"), cRZString("Driver"), value))
		{
			// (0x009907E5: the text is read before the other arguments are pushed)
			const char *text = value.ToChar();
			sscanf(text, "%X", &currentDriverID);
		}
		driver = GetGDriverByID(currentDriverID);
		if (!driver)
		{
			currentDriverID = 0x7ACA35C6;
			driver = GetGDriverByID(currentDriverID);
		}
	}
	if (driver)
	{
		SetGDriver(driver);
		return true;
	}
	return false;
}
#pragma code_seg()
