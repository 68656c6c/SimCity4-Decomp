#include "cIGZIStream.h"
#include "cSC4TripData.h"

cIGZIStream &operator>>(cIGZIStream &stream, std::vector<uint8_t> &bytes);   // 0x005DB520

#pragma code_seg(".text$0070E160")
bool cSC4TripData::Read(cIGZIStream &stream)
{
	uint32_t version;
	stream.GetUint32(version);
	stream >> route;
	stream >> returnRoute;
	stream.GetUint32(travellers);
	stream.GetUint8(wealth);
	stream.GetUint8(strategy);
	stream.GetUint8(flags);
	stream.GetUint8(state);
	stream.GetSint16(destinationX);
	stream.GetSint16(destinationZ);
	stream.GetFloat32(cost);
	if (version > 1)
		stream.GetUint32(travelTypes);
	else
		travelTypes = 0;
	return !stream.GetError();
}
#pragma code_seg()
