// cSC4ImportCityDialog_00779060::GZOnAttach, 0x779060: fills the tree with the cities of every region and of the
// downloads directory.
#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cISC4App.h"

#include <new>
#include "cRZRect.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4RegionalCity.h"


typedef std::list<cRZAutoRefCount<cISC4RegionalCity>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4RegionalCity> > > CityList_00779060;   // clear(): 0x411DF0

// localized text looked up by resource key
class cSLBuffer_00779060 {
public:
	cSLBuffer_00779060(int, uint32_t group, uint32_t instance, bool, int);   // 0x602B70
	virtual ~cSLBuffer_00779060();                                          // 0x602BE0
	const char *ToChar() const { return text; }
private:
	const char *text;       // +0x4
	char pad_0x08[0x28];
};

struct cIGZWinTreeView_00779060 {
	virtual void vfn_0x00(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual int AddImage(const char *name, const cRZRect &source);   // +0x50
};
struct cISC4Region_00779060 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual const cIGZString &GetName();                             // +0xc
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void Init();                                             // +0x20
	virtual void Shutdown();                                           // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual void GetAllCities(CityList_00779060 &cities);                        // +0x44
};
struct cISC4Nation {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual uint32_t GetRegionCount();                               // +0x18
	virtual void vfn_0x1c();
	virtual cISC4Region_00779060 *GetCurrentRegion();                         // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual cISC4Region_00779060 *GetRegion(uint32_t index);                  // +0x2c
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual const cIGZString &GetDownloadsDirectory();               // +0x3c
};
extern cISC4App *gSC4App_00779060;                                              // 0xB43C94

struct LocaleFilter_00779060;
bool GetLocalizedString_00779060(cRZString &text, uint32_t group, uint32_t instance, LocaleFilter_00779060 *filter);   // 0x603040
void LoadCitiesFromDirectory_00779060(CityList_00779060 &cities, const cRZString &directory);                          // 0x4A58D0

template <class T> inline cRZAutoRefCount<T> QueryAs_00779060(cIGZWin *object, uint32_t iid)
{
	cRZAutoRefCount<T> result;
	object->QueryInterface(iid, (void **)&result.p);
	return result;
}

class cSC4ImportCityDialog_00779060 {
public:
	void GZOnAttach();
private:
	void AddCities_00779060(cIGZWinTreeView_00779060 *tree, CityList_00779060 &cities, const cIGZString &title, int regionIndex, bool downloads);   // 0x778E20
	char pad_0x00[0xc];
	cIGZWin *window;               // +0xc
	char pad_0x10[0xc];
	int mode;                      // +0x1c
	char pad_0x20[0x28];
	int images[8];                 // +0x48
};
#pragma code_seg(".text$00779060")
void cSC4ImportCityDialog_00779060::GZOnAttach()
{
	cIGZWinTreeView_00779060 *tree = QueryAs_00779060<cIGZWinTreeView_00779060>(window->GetChildWindowFromIDRecursive(0x1000), 0x3ae8bad2);
	cISC4Nation *regionManager = gSC4App_00779060->GetNation();
	cISC4Region_00779060 *currentRegion = regionManager->GetCurrentRegion();
	uint32_t regionCount = regionManager->GetRegionCount();
	switch (mode)
	{
		case 1: window->GetChildWindowFromIDRecursive(0x2000)->SetFlag(true, true); break;
		case 2: window->GetChildWindowFromIDRecursive(0x2001)->SetFlag(true, true); break;
		case 4: window->GetChildWindowFromIDRecursive(0x2002)->SetFlag(true, true); break;
	}
	if (images[0] == -1)
	{
		cSLBuffer_00779060 imageName_00779060(0, 0x46a006b0, 0x1441624a, true, 0);
		images[0] = tree->AddImage(imageName_00779060.ToChar(), cRZRect(0, 0, 0, 0));
	}
	if (images[1] == -1)
	{
		cSLBuffer_00779060 imageName_00779060(0, 0x46a006b0, 0x1441624b, true, 0);
		images[1] = tree->AddImage(imageName_00779060.ToChar(), cRZRect(0, 0, 0, 0));
	}
	if (images[2] == -1)
		images[2] = images[0];
	if (images[3] == -1)
		images[3] = images[1];
	if (images[4] == -1)
	{
		cSLBuffer_00779060 imageName_00779060(0, 0x46a006b0, 0x1441624c, true, 0);
		images[4] = tree->AddImage(imageName_00779060.ToChar(), cRZRect(0, 0, 0, 0));
	}
	if (images[5] == -1)
		images[5] = images[4];
	if (images[6] == -1)
		images[6] = images[4];
	if (images[7] == -1)
		images[7] = images[4];

	CityList_00779060 cities;
	for (uint32_t index = 0; index < regionCount; index++)
	{
		cISC4Region_00779060 *region = regionManager->GetRegion(index);
		if (region != currentRegion)
			region->Init();
		region->GetAllCities(cities);
		AddCities_00779060(tree, cities, region->GetName(), index, false);
		cities.clear();
		if (region != currentRegion)
			region->Shutdown();
	}

	cRZString downloads;
	if (!GetLocalizedString_00779060(downloads, 0x6a231eaa, 0x2a8f9a7d, 0))
		static_cast<std::string &>(downloads) = "Downloads";
	const cIGZString &directory = regionManager->GetDownloadsDirectory();
	LoadCitiesFromDirectory_00779060(cities, cRZString(directory.Data(), directory.Strlen()));
	AddCities_00779060(tree, cities, downloads, -1, true);
	CityList_00779060::iterator end = cities.end();
	for (CityList_00779060::iterator city = cities.begin(); city != end; ++city)
		(*city)->Shutdown();
}
#pragma code_seg()
