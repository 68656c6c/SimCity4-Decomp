#include <list>
#include <string>
#include <algorithm>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
// The game's STLport copies char * ranges with a byte loop, not memmove (as in 00498270).
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
// reconstruction/include/cIGZString.h and cRZString.h, with the constructors that this function expands defined inline.
// codegen-only: novtable on cIGZString, as in the matched 00498270.
class __declspec(novtable) cIGZString
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length) : std::string(src, src + length), refCount(0) {}
	virtual ~cRZString() {}
	void MakeLower();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);
protected:
	uint32_t refCount;
};

class cRZDirectory_00498CF0
{
public:
	cRZDirectory_00498CF0(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x91BD31
	~cRZDirectory_00498CF0();                                                                           // 0x91B2F7
	bool GetFilesRecursive(const cRZString &path, std::list<cRZString> &out, bool recurse);     // 0x91BD88
	static bool DoesAnyEntryExistThatMatchesPattern(const cRZString &pattern);                 // 0x91B312
	static bool RemoveDirectoryTree(const cRZString &path, bool recurse);                      // 0x91BF93
	static bool DoesDirectoryExist(const cRZString &path);                                     // 0x91B6CA
	char pad_0x00[0x34];
};
class cRZFile
{
public:
	static bool Copy(const cIGZString &from, const cIGZString &to, bool overwrite);           // 0x91A2F9
	static bool SetAttribute(const cIGZString &path, uint32_t attributes, bool set);         // 0x91A035
};
void GetApplicationDirectory_00498CF0(cRZString &directory);                                        // 0x602230

struct cISC4RegionalCity_00498CF0
{
	virtual void vfn_0x00_00498CF0(); virtual void vfn_0x04_00498CF0();
	virtual uint32_t Release();                                        // +0x08
	virtual void vfn_0x0c_00498CF0();
	virtual bool Shutdown();                                          // +0x10
	virtual bool GetPosition(long &cellX, long &cellZ) const;              // +0x14
	virtual void vfn_0x18_00498CF0(); virtual void vfn_0x1c_00498CF0(); virtual void vfn_0x20_00498CF0(); virtual void vfn_0x24_00498CF0(); virtual void vfn_0x28_00498CF0(); virtual void vfn_0x2c_00498CF0(); virtual void vfn_0x30_00498CF0(); virtual void vfn_0x34_00498CF0(); virtual void vfn_0x38_00498CF0(); virtual void vfn_0x3c_00498CF0(); virtual void vfn_0x40_00498CF0(); virtual void vfn_0x44_00498CF0(); virtual void vfn_0x48_00498CF0(); virtual void vfn_0x4c_00498CF0(); virtual void vfn_0x50_00498CF0(); virtual void vfn_0x54_00498CF0(); virtual void vfn_0x58_00498CF0(); virtual void vfn_0x5c_00498CF0(); virtual void vfn_0x60_00498CF0(); virtual void vfn_0x64_00498CF0(); virtual void vfn_0x68_00498CF0(); virtual void vfn_0x6c_00498CF0(); virtual void vfn_0x70_00498CF0(); virtual void vfn_0x74_00498CF0(); virtual void vfn_0x78_00498CF0(); virtual void vfn_0x7c_00498CF0();
	virtual void SetCitySaveFilePath(const cIGZString &path);                       // +0x80
};
struct cISC4Region_00498CF0
{
	virtual void vfn_0x00_00498CF0(); virtual void vfn_0x04_00498CF0(); virtual void vfn_0x08_00498CF0(); virtual void vfn_0x0c_00498CF0(); virtual void vfn_0x10_00498CF0();
	virtual const cIGZString *GetDirectoryName();                      // +0x14
	virtual void vfn_0x18_00498CF0(); virtual void vfn_0x1c_00498CF0(); virtual void vfn_0x20_00498CF0(); virtual void vfn_0x24_00498CF0(); virtual void vfn_0x28_00498CF0(); virtual void vfn_0x2c_00498CF0(); virtual void vfn_0x30_00498CF0(); virtual void vfn_0x34_00498CF0(); virtual void vfn_0x38_00498CF0(); virtual void vfn_0x3c_00498CF0();
	virtual bool MoveCity(cISC4Region_00498CF0 *region, cISC4RegionalCity_00498CF0 *city, long cellX, long cellZ);   // +0x40
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
};
int SC4ReadBinaryRecord_00498CF0(const cGZPersistResourceKey &key, const cRZString &path);    // 0x5DBDC0
bool SC4LoadRegionalCity_00498CF0(const cIGZString &path, cISC4RegionalCity_00498CF0 **city);              // 0x5DC220

struct tTutorialCity_00498CF0               // list element of 0x4B6B10
{
	uint32_t id;
	int field_0x04, field_0x08, field_0x0c;
	bool field_0x10;
	cRZString name;                // +0x14
};
class cSC4TutorialRegistry_00498CF0
{
public:
	void GetRegionDirNames(std::list<cRZString> *names);                              // 0x4B66C0
	cRZString GetTutorialRegionDefaultDirName(long key);                                             // 0x4B6F60
	bool GetCities(std::list<tTutorialCity_00498CF0> *cities, cISC4Region_00498CF0 *region);         // 0x4B6B10
	void SetActive(uint32_t id, bool installed);                            // 0x4B5D80
};
struct cIGZWin { virtual void vfn_0x00_00498CF0(); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_00498CF0(); virtual void vfn_0x10_00498CF0(); virtual void vfn_0x14_00498CF0(); virtual void vfn_0x18_00498CF0(); virtual void vfn_0x1c_00498CF0(); virtual void vfn_0x20_00498CF0(); virtual void vfn_0x24_00498CF0(); virtual void vfn_0x28_00498CF0(); virtual void vfn_0x2c_00498CF0(); virtual void vfn_0x30_00498CF0(); virtual void vfn_0x34_00498CF0(); virtual void vfn_0x38_00498CF0(); virtual void vfn_0x3c_00498CF0(); virtual void vfn_0x40_00498CF0(); virtual void vfn_0x44_00498CF0(); virtual void vfn_0x48_00498CF0(); virtual void vfn_0x4c_00498CF0(); virtual void vfn_0x50_00498CF0(); virtual void vfn_0x54_00498CF0(); virtual void vfn_0x58_00498CF0(); virtual void vfn_0x5c_00498CF0(); virtual void vfn_0x60_00498CF0(); virtual void vfn_0x64_00498CF0(); virtual void vfn_0x68_00498CF0(); virtual void vfn_0x6c_00498CF0(); virtual void vfn_0x70_00498CF0(); virtual void vfn_0x74_00498CF0(); virtual void vfn_0x78_00498CF0(); virtual void vfn_0x7c_00498CF0(); virtual void vfn_0x80_00498CF0(); virtual void vfn_0x84_00498CF0(); virtual void vfn_0x88_00498CF0(); virtual void vfn_0x8c_00498CF0(); virtual void vfn_0x90_00498CF0(); virtual void vfn_0x94_00498CF0(); virtual void vfn_0x98_00498CF0(); virtual void vfn_0x9c_00498CF0(); virtual void vfn_0xa0_00498CF0(); virtual void vfn_0xa4_00498CF0(); virtual void vfn_0xa8_00498CF0(); virtual void vfn_0xac_00498CF0(); virtual void vfn_0xb0_00498CF0(); virtual void vfn_0xb4_00498CF0(); virtual void vfn_0xb8_00498CF0(); virtual void vfn_0xbc_00498CF0(); virtual void vfn_0xc0_00498CF0(); virtual void vfn_0xc4_00498CF0(); virtual void vfn_0xc8_00498CF0(); virtual void vfn_0xcc_00498CF0(); virtual void vfn_0xd0_00498CF0(); virtual void vfn_0xd4_00498CF0(); virtual void vfn_0xd8_00498CF0(); virtual void vfn_0xdc_00498CF0(); virtual void vfn_0xe0_00498CF0(); virtual void vfn_0xe4_00498CF0(); virtual void vfn_0xe8_00498CF0(); virtual void vfn_0xec_00498CF0(); virtual void vfn_0xf0_00498CF0(); virtual void vfn_0xf4_00498CF0(); virtual void vfn_0xf8_00498CF0(); virtual uint32_t GetID(); };   // +0xfc
struct cWinSC4App_00498CF0
{
	void DestroyCurrentScreen();         // 0x4E0E70
	void CreateRegionScreen();           // 0x4E0D40
	char pad_0x00[0xec];
	cRZAutoRefCount<cIGZWin> currentScreen;   // +0xec
};
struct cISC4FeatureManager_00498CF0 { virtual void vfn_0x00_00498CF0(); virtual void vfn_0x04_00498CF0(); virtual void vfn_0x08_00498CF0(); virtual void vfn_0x0c_00498CF0(); virtual void vfn_0x10_00498CF0(); virtual void vfn_0x14_00498CF0(); virtual void vfn_0x18_00498CF0(); virtual long GetCurrentExpansionPack() const; };   // +0x1c
class cISC4App_00498CF0
{
public:
	virtual void vfn_0x00_00498CF0(); virtual void vfn_0x04_00498CF0(); virtual void vfn_0x08_00498CF0(); virtual void vfn_0x0c_00498CF0(); virtual void vfn_0x10_00498CF0(); virtual void vfn_0x14_00498CF0(); virtual void vfn_0x18_00498CF0(); virtual void vfn_0x1c_00498CF0(); virtual void vfn_0x20_00498CF0(); virtual void vfn_0x24_00498CF0(); virtual void vfn_0x28_00498CF0(); virtual void vfn_0x2c_00498CF0(); virtual void vfn_0x30_00498CF0(); virtual void vfn_0x34_00498CF0(); virtual void vfn_0x38_00498CF0(); virtual void vfn_0x3c_00498CF0(); virtual void vfn_0x40_00498CF0(); virtual void vfn_0x44_00498CF0(); virtual void vfn_0x48_00498CF0(); virtual void vfn_0x4c_00498CF0(); virtual void vfn_0x50_00498CF0(); virtual void vfn_0x54_00498CF0(); virtual void vfn_0x58_00498CF0(); virtual void vfn_0x5c_00498CF0(); virtual void vfn_0x60_00498CF0(); virtual void vfn_0x64_00498CF0(); virtual void vfn_0x68_00498CF0(); virtual void vfn_0x6c_00498CF0(); virtual void vfn_0x70_00498CF0(); virtual void vfn_0x74_00498CF0(); virtual void vfn_0x78_00498CF0(); virtual void vfn_0x7c_00498CF0();
	virtual cISC4FeatureManager_00498CF0 *GetFeatureManager() const;       // +0x80
	virtual void vfn_0x84_00498CF0(); virtual void vfn_0x88_00498CF0(); virtual void vfn_0x8c_00498CF0(); virtual void vfn_0x90_00498CF0(); virtual void vfn_0x94_00498CF0(); virtual void vfn_0x98_00498CF0(); virtual void vfn_0x9c_00498CF0(); virtual void vfn_0xa0_00498CF0(); virtual void vfn_0xa4_00498CF0(); virtual void vfn_0xa8_00498CF0(); virtual void vfn_0xac_00498CF0(); virtual void vfn_0xb0_00498CF0(); virtual void vfn_0xb4_00498CF0(); virtual void vfn_0xb8_00498CF0(); virtual void vfn_0xbc_00498CF0(); virtual void vfn_0xc0_00498CF0();
	virtual cSC4TutorialRegistry_00498CF0 *GetTutorialRegistry();   // +0xc4
};
// The global points to the cISC4App_00498CF0 part of the application (base at +0x0c, constructor 0x0044ACD0), as in the matched 004555F0.
class cSC4AppBase0_00498CF0 { public: virtual void vfn_0x00_00498CF0(); };
class cSC4AppBase1_00498CF0 { public: virtual void vfn_0x00_00498CF0(); };
class cSC4AppBase2_00498CF0 { public: virtual void vfn_0x00_00498CF0(); };
class cSC4AppBase4_00498CF0 { public: virtual void vfn_0x00_00498CF0(); };
class cSC4AppBase5_00498CF0 { public: virtual void vfn_0x00_00498CF0(); };
class cSC4App_00498CF0 : public cSC4AppBase0_00498CF0, public cSC4AppBase1_00498CF0, public cSC4AppBase2_00498CF0, public cISC4App_00498CF0, public cSC4AppBase4_00498CF0, public cSC4AppBase5_00498CF0
{
public:
	char pad_0x18[0x38];
	cWinSC4App_00498CF0 *window;                                // +0x50
};
extern cISC4App_00498CF0 *DAT_00b43c94_00498CF0;
class cISC4City_00498CF0;
extern cISC4City_00498CF0 *DAT_00b43cec_00498CF0;
class cSC4Nation_00498CF0
{
public:
	virtual void vfn_0x00_00498CF0(); virtual void vfn_0x04_00498CF0(); virtual void vfn_0x08_00498CF0(); virtual void vfn_0x0c_00498CF0(); virtual void vfn_0x10_00498CF0();
	virtual const cIGZString *GetRegionDirectory_00498CF0();                    // +0x14
	virtual uint32_t GetRegionCount_00498CF0() const;                      // +0x18
	virtual void vfn_0x1c_00498CF0(); virtual void vfn_0x20_00498CF0();
	virtual bool SetActiveRegion_00498CF0(uint32_t index);                     // +0x24
	virtual void vfn_0x28_00498CF0();
	virtual cISC4Region_00498CF0 *GetRegion_00498CF0(uint32_t index);         // +0x2c
	virtual bool DeleteRegion_00498CF0(uint32_t index);                   // +0x30
	virtual int AddNewRegion_00498CF0(const cIGZString &name);           // +0x34
	virtual void ResetTutorialCities();                     // +0x38
};
#pragma code_seg(".text$00498CF0")
void cSC4Nation_00498CF0::ResetTutorialCities()
{
	// Names returned by an interface are held in a pointer first. For Data()/Strlen() the matched 00498750, 004A5BE0 and 004A6CD0 do the
	// same; for the two calls of Append the only support is the matched 00417AF0. The function matches with any five of the six pointers,
	// so the bytes show how many locals there are, not which ones.
	if (!DAT_00b43c94_00498CF0 || DAT_00b43cec_00498CF0)
		return;
	cSC4App_00498CF0 *app = static_cast<cSC4App_00498CF0 *>(DAT_00b43c94_00498CF0);
	cWinSC4App_00498CF0 *window = app->window;
	cSC4TutorialRegistry_00498CF0 *registry = app->GetTutorialRegistry();
	bool regionScreenOpen = false;
	// 0xea659793 is the window ID that cSC4WinRegionScreen gives itself (0x007B1900)
	if (window->currentScreen && window->currentScreen->GetID() == 0xea659793)
		regionScreenOpen = true;
	std::list<cRZString> names;
	registry->GetRegionDirNames(&names);
	cRZString current(registry->GetTutorialRegionDefaultDirName(app->GetFeatureManager()->GetCurrentExpansionPack()));
	std::list<cRZString>::iterator found = std::find(names.begin(), names.end(), current);
	if (found != names.end())
	{
		cRZString name(*found);
		names.erase(found);
		names.push_back(name);
	}
	if (regionScreenOpen)
		window->DestroyCurrentScreen();
	while (!names.empty())
	{
		cRZString name(names.front());
		names.pop_front();
		cISC4Region_00498CF0 *region = 0;
		int index = -1;
		for (uint32_t i = 0; i < GetRegionCount_00498CF0(); i++)
		{
			cISC4Region_00498CF0 *candidate = GetRegion_00498CF0(i);
			if (candidate)
			{
				const cIGZString *directoryName = candidate->GetDirectoryName();
				cRZString directory(directoryName->Data(), directoryName->Strlen());
				directory.MakeLower();
				if (directory == name)
				{
					index = i;
					region = candidate;
					break;
				}
			}
		}
		if (region)
		{
			const cIGZString *regionDirectory = GetRegionDirectory_00498CF0();
			cRZString path(regionDirectory->Data(), regionDirectory->Strlen());
			const cIGZString *directoryName = region->GetDirectoryName();
			path.Append(*directoryName);
			path += "\\";
			if (!cRZDirectory_00498CF0::DoesDirectoryExist(path)
				|| !cRZDirectory_00498CF0::DoesAnyEntryExistThatMatchesPattern(path + cRZString("*.sc4"))
				|| !cRZDirectory_00498CF0::DoesAnyEntryExistThatMatchesPattern(path + cRZString("region.ini")))
			{
				DeleteRegion_00498CF0(index);
				region = 0;
			}
		}
		else
		{
			const cIGZString *regionDirectory = GetRegionDirectory_00498CF0();
			cRZString path(regionDirectory->Data(), regionDirectory->Strlen());
			path.Append(name);
			path += "\\";
			cRZDirectory_00498CF0::RemoveDirectoryTree(path, true);
		}
		bool created = false;
		if (!region)
		{
			index = AddNewRegion_00498CF0(name);
			region = GetRegion_00498CF0(index);
			created = true;
			if (!region)
				return;
		}
		const cIGZString *regionDirectory = GetRegionDirectory_00498CF0();
		cRZString path(regionDirectory->Data(), regionDirectory->Strlen());
		const cIGZString *directoryName = region->GetDirectoryName();
		path.Append(*directoryName);
		path += "\\";
		if (created)
		{
			cRZString source;
			GetApplicationDirectory_00498CF0(source);
			source += "Regions";
			source += "\\";
			source += name;
			source += "\\";
			uint32_t length = source.size();
			cRZDirectory_00498CF0 directory(source, false, false, false);
			std::list<cRZString> files;
			directory.GetFilesRecursive(source, files, true);
			for (std::list<cRZString>::iterator it = files.begin(); it != files.end(); ++it)
			{
				cRZString &file = *it;
				cRZString destination(path + file.substr(length));
				cRZFile::Copy(file, destination, true);
				cRZFile::SetAttribute(destination, 2, true);
			}
		}
		SetActiveRegion_00498CF0(index);
		// own block: the city list shares its slot with the loop counter above
		{
			std::list<tTutorialCity_00498CF0> cities;
			registry->GetCities(&cities, region);
			cRZString cityPath_00498CF0(path + "Tutorial-City");
			while (!cities.empty())
			{
				uint32_t id = cities.front().id;
				cGZPersistResourceKey key(0x6a5b7bf5, 0x6a5b7b57, id);
				cRZString file;
				cRZString unused;   // allocated and freed in the original, never used
				file.Sprintf("%s-%08x.sc4", cityPath_00498CF0.ToChar(), id);
				int copied = SC4ReadBinaryRecord_00498CF0(key, file);
				cISC4RegionalCity_00498CF0 *city = 0;
				if (copied != -1 && SC4LoadRegionalCity_00498CF0(file, &city))
				{
					city->SetCitySaveFilePath(file);
					long cellX, cellZ;
					city->GetPosition(cellX, cellZ);
					region->MoveCity(region, city, cellX, cellZ);
					city->Shutdown();
					city->Release();
					registry->SetActive(id, true);
				}
				else
					registry->SetActive(id, false);
				cities.pop_front();
			}
		}
	}
	if (regionScreenOpen)
		window->CreateRegionScreen();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
