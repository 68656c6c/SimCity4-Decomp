#include "cIGZIStream.h"
#include "cISC4Occupant.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB3C0")
cIGZIStream &operator>>(cIGZIStream &stream, SC4OccupantList &occupants)
{
	uint32_t count;
	occupants.clear();
	stream.GetUint32(count);
	if (count < 10000000)
	{
		while (count != 0)
		{
			count--;
			cISC4Occupant *occupant;
			SC4ReadGZSerializable(stream, 0x26bb767e, (void **)&occupant, false);
			occupants.push_back(occupant);
		}
	}
	return stream;
}
#pragma code_seg()
