#include "cIGZOStream.h"
#include "cISC4City.h"
#include "cISC4RegionalCity.h"
#include "cSC4App.h"

bool SC4WriteGZSerializable(cIGZOStream &stream, const cIGZUnknown *object);                        // 0x005D99A0
bool SC4WriteRegionalCity(cIGZPersistDBSegment *segment, const cISC4RegionalCity *regionalCity);   // 0x005DC1A0

#pragma code_seg(".text$004545D0")
bool cSC4App::Write(cIGZOStream &stream, cIGZPersistDBSegment *segment) const
{
	stream.SetUint16(2);
	if (SC4WriteGZSerializable(stream, mCity))
	{
		if (mRegionalCity)
			return SC4WriteRegionalCity(segment, *mRegionalCity);
		return true;
	}
	return false;
}
#pragma code_seg()
