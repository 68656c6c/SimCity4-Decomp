#include "cIGZOStream.h"
#include "cSC4TripData.h"

cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<uint8_t> &bytes);   // 0x005DADA0

#pragma code_seg(".text$0070E0B0")
bool cSC4TripData::Write(cIGZOStream &stream) const
{
	stream.SetUint32(2);   // version
	stream << route;
	stream << returnRoute;
	stream.SetUint32(travellers);
	stream.SetUint8(wealth);
	stream.SetUint8(strategy);
	stream.SetUint8(flags);
	stream.SetUint8(state);
	stream.SetSint16(destinationX);
	stream.SetSint16(destinationZ);
	stream.SetFloat32(cost);
	stream.SetUint32(travelTypes);
	return !stream.GetError();
}
#pragma code_seg()
