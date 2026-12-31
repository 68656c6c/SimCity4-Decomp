#include <list>
#include <vector>
#include <string>
#include <stddef.h>
#include <new>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cRZDirectoryEntry.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4RegionalCity.h"

class cRZDirectory_004A58D0;
class cRZDirectory_004A58D0
{
public:
	cRZDirectory_004A58D0(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);
	~cRZDirectory_004A58D0();
	uint32_t GetEntryCount();
	cRZDirectoryEntry *GetNthEntry(uint32_t index);
	static bool DoesDirectoryExist(const cRZString &path);
	char data[0x34];
};
bool RZGetFileExtension_004A58D0(const cIGZString &path, cIGZString &ext);
namespace cRZFile {
	bool CheckAttributes(const cIGZString &path, uint32_t attr);
	bool SetAttributes(const cIGZString &path, uint32_t attr, bool on);
}

typedef std::list<cRZAutoRefCount<cISC4RegionalCity>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4RegionalCity> > > CityList_004A58D0;
// codegen-only: this is the list's own base destructor (0x411FE0: clear, then free the head node) written
// out as a noinline specialization, because cl inlines the template's copy into LoadCities while the
// original calls it there.
template <> inline __declspec(noinline) std::_List_base<cRZAutoRefCount<cISC4RegionalCity>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4RegionalCity> > >::~_List_base()
{
	clear();
	_M_node.deallocate(_M_node._M_data, 1);
}
bool __cdecl ReadCityFile_004A58D0(const cRZString &path, cISC4RegionalCity **city);
extern const char *gCityFileExtension_004A58D0;

//@@block 004A58D0
#pragma code_seg(".text$004A58D0")
void __cdecl LoadCitiesFromDirectory_004A58D0(CityList_004A58D0 *list, cRZString *dir)
{
	if (!cRZDirectory_004A58D0::DoesDirectoryExist(*dir))
		return;
	cRZDirectory_004A58D0 d(*dir, true, false, false);
	uint32_t count = d.GetEntryCount();
	for (uint32_t i = 0; i < count; i++)
	{
		cRZDirectoryEntry *entry = d.GetNthEntry(i);
		if (entry->flags == 8)
		{
			cRZString ext;
			RZGetFileExtension_004A58D0(entry->name, ext);
			if (ext == gCityFileExtension_004A58D0)
			{
				cRZString path(*static_cast<std::string *>(dir) + *static_cast<std::string *>(&entry->name));
				cISC4RegionalCity *city = 0;
				if (ReadCityFile_004A58D0(path, &city))
				{
					if (!cRZFile::CheckAttributes(path, 2))
						cRZFile::SetAttributes(path, 2, true);
					list->push_back(cRZAutoRefCount<cISC4RegionalCity>(city));
					city->SetCitySaveFilePath(path);
					city->Release();
				}
			}
		}
	}
}
#pragma code_seg()
//@@block 004A6330
struct cIGZApp
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual cIGZString *GetUserDirectory();     // +0x14
};
struct cISC4App
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84();
	virtual cIGZApp *GetNation();                   // +0x88
};
extern cISC4App *DAT_00b43c94;

struct CityLocation { int x, z; int sizeShift; };
class cSC4Region
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void InsertCity(cISC4RegionalCity *city);   // +0x30
	bool Overlaps(cISC4RegionalCity *city);             // 0x4A4970
	void LoadCities();

	char pad_0x04[0x1c];
	cRZString directoryName;              // +0x20
	char pad_0x34[0xc];
	CityList_004A58D0 misplacedCities;             // +0x40
	std::vector<CityLocation> locations;  // +0x44
};
#pragma code_seg(".text$004A6330")
void cSC4Region::LoadCities()
{
	cIGZString *userDirectory = DAT_00b43c94->GetNation()->GetUserDirectory();
	uint32_t length = userDirectory->Strlen();
	cRZString path(userDirectory->Data(), length);
	path.append(*static_cast<std::string *>(&directoryName));
	path.push_back('\\');
	CityList_004A58D0 cities;
	LoadCitiesFromDirectory_004A58D0(&cities, &path);
	CityList_004A58D0::iterator it = cities.begin();
	while (it != cities.end())
	{
		cISC4RegionalCity *city = (*it).p;
		if (!Overlaps(city))
		{
			int x, z, w, h;
			city->GetPosition(x, z);
			city->GetCitySize(w, h);
			for (std::vector<CityLocation>::iterator location = locations.begin(); location != locations.end(); ++location)
			{
				if ((uint32_t)((z - location->z) | (x - location->x)) < (uint32_t)(1 << location->sizeShift))
				{
					if (location->x == x && location->z == z && (1 << location->sizeShift) == w)
					{
						InsertCity(city);
						it = cities.erase(it);
						goto nextCity;
					}
					break;
				}
			}
		}
		++it;
nextCity:;
	}
	misplacedCities.splice(misplacedCities.end(), cities);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4Region/SUB12180349_004A58D0_MU.cpp
// merge-vas: 004A6330
