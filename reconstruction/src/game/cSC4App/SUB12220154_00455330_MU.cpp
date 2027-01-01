#include <list>
#include <string>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4RegionalCity.h"
#include "cSC4App.h"

typedef cRZAutoRefCount<cISC4RegionalCity> CityRef_00455330;
typedef std::list<CityRef_00455330, cGZAllocatorServiceSTLAllocator<CityRef_00455330> > CityList_00455330;
struct cISC4Region
{
	virtual void vfn_0x00_00455330(); virtual void vfn_0x04_00455330(); virtual void vfn_0x08_00455330(); virtual void vfn_0x0c_00455330(); virtual void vfn_0x10_00455330(); virtual void vfn_0x14_00455330(); virtual void vfn_0x18_00455330(); virtual void vfn_0x1c_00455330();
	virtual void vfn_0x20_00455330(); virtual void vfn_0x24_00455330(); virtual void vfn_0x28_00455330();
	virtual CityRef_00455330 *GetCity(int x, int z);       // +0x2c
	virtual void vfn_0x30_00455330();
	virtual void RemoveCity(CityRef_00455330 *const &city);   // +0x34
	virtual void vfn_0x38_00455330();
	virtual void ReloadCity(CityRef_00455330 *const &city);   // +0x3c
	virtual void vfn_0x40_00455330();
	virtual void GetAllCities(CityList_00455330 *list);    // +0x44
};
struct IService_00b43ca8_00455330
{
	virtual void vfn_0x00_00455330(); virtual void vfn_0x04_00455330(); virtual void vfn_0x08_00455330(); virtual void vfn_0x0c_00455330(); virtual void vfn_0x10_00455330(); virtual void vfn_0x14_00455330(); virtual void vfn_0x18_00455330(); virtual void vfn_0x1c_00455330();
	virtual void vfn_0x20_00455330(); virtual void vfn_0x24_00455330(); virtual void vfn_0x28_00455330(); virtual void vfn_0x2c_00455330(); virtual void vfn_0x30_00455330(); virtual void vfn_0x34_00455330(); virtual void vfn_0x38_00455330(); virtual void vfn_0x3c_00455330();
	virtual void vfn_0x40_00455330(); virtual void vfn_0x44_00455330(); virtual void vfn_0x48_00455330(); virtual void vfn_0x4c_00455330(); virtual void vfn_0x50_00455330(); virtual void vfn_0x54_00455330(); virtual void vfn_0x58_00455330(); virtual void vfn_0x5c_00455330();
	virtual void vfn_0x60_00455330(); virtual void vfn_0x64_00455330(); virtual void vfn_0x68_00455330(); virtual void vfn_0x6c_00455330(); virtual void vfn_0x70_00455330(); virtual void vfn_0x74_00455330(); virtual void vfn_0x78_00455330(); virtual void vfn_0x7c_00455330();
	virtual void vfn_0x80_00455330(); virtual void vfn_0x84_00455330(); virtual void vfn_0x88_00455330(); virtual void vfn_0x8c_00455330(); virtual void vfn_0x90_00455330(); virtual void vfn_0x94_00455330(); virtual void vfn_0x98_00455330(); virtual void vfn_0x9c_00455330();
	virtual void vfn_0xa0_00455330(); virtual void vfn_0xa4_00455330(); virtual void vfn_0xa8_00455330(); virtual void vfn_0xac();
};
extern IService_00b43ca8_00455330 *DAT_00b43ca8_00455330;
#pragma code_seg(".text$00455330")
bool cSC4App::CloseCity()
{
	bool closed = false;
	if (PartialCloseCity())
	{
		if (mRegionalCity)
		{
			cRZString path;
			(*mRegionalCity)->GetCitySaveFilePath(path);
			cISC4Region *region = GetRegion();
			if (path.empty())
				region->RemoveCity(mRegionalCity);
			else
			{
				CityList_00455330 cities;
				region->GetAllCities(&cities);
				int cityX, cityZ, cityW, cityH;
				(*mRegionalCity)->GetPosition(cityX, cityZ);
				(*mRegionalCity)->GetCitySize(cityW, cityH);
				CityList_00455330::iterator end = cities.end();
				for (CityList_00455330::iterator it = cities.begin(); it != end; ++it)
				{
					int x, z, w, h;
					(*it)->GetPosition(x, z);
					(*it)->GetCitySize(w, h);
					if ((uint32_t)(w - cityX + x) <= (uint32_t)(w + cityW) && (uint32_t)(h - cityZ + z) <= (uint32_t)(h + cityH))
					{
						if (*it == *mRegionalCity)
							region->ReloadCity(mRegionalCity);
						else
							region->ReloadCity(region->GetCity(x, z));
					}
				}
			}
		}
		closed = true;
	}
	if (DAT_00b43ca8_00455330)
		DAT_00b43ca8_00455330->vfn_0xac();
	return closed;
}
#pragma code_seg()
