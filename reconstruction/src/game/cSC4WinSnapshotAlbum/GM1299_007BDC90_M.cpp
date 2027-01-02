#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4Nation.h"
#include "cISC4Region.h"
#include "cSC4WinSnapshotAlbum.h"

extern cISC4City *DAT_00b43cec;
extern cISC4App *DAT_00b43c94;

#pragma code_seg(".text$007BDC90")
bool cSC4WinSnapshotAlbum::GoToAlbumForCurrentCity(bool create)
{
	cRZString name;
	uint32_t cityID;
	cISC4City *city = DAT_00b43cec;
	if (city)
	{
		city->GetCityName(name);
		cityID = city->GetCitySerialNumber();
	}
	else
	{
		static_cast<cIGZString &>(name) = *DAT_00b43c94->GetNation()->GetActiveRegion()->GetName();
		cityID = 0x10000000;
	}
	return GoToAlbum(name, cityID, create);
}
#pragma code_seg()
