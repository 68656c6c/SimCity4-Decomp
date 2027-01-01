#include "cIGZIStream.h"
#include "cIGZPersistDBSegment.h"
#include "cISC4City.h"
#include "cISC4RegionalCity.h"
#include "cSC4App.h"

bool SC4ReadGZSerializable(cIGZIStream &stream, uint32_t classID, void **object, bool addRef);   // 0x005D9730
bool SC4ReadRegionalCity(cIGZPersistDBSegment *segment, cISC4RegionalCity *&city);               // 0x005DC070

#pragma code_seg(".text$00454620")
bool cSC4App::Read(cIGZIStream &stream, cIGZPersistDBSegment *segment)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version == 2 && SC4ReadGZSerializable(stream, 0x66ba4db5, reinterpret_cast<void **>(&mCity), false))
	{
		cISC4RegionalCity *city = 0;
		if (SC4ReadRegionalCity(segment, city))
		{
			if (*mRegionalCity)
				(*mRegionalCity)->Shutdown();
			*mRegionalCity = city;
			city->Release();
		}
		return true;
	}
	return false;
}
#pragma code_seg()
