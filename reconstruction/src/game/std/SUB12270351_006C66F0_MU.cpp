#include <deque>
#include "cIGZOStream.h"
#include "cSC4LotDeveloper.h"

bool SC4WriteGZSerializable(cIGZOStream &stream, const cIGZUnknown *object);   // 0x005D99A0
cIGZOStream &operator<<(cIGZOStream &stream, bool value);                      // 0x005D9FD0

#pragma code_seg(".text$006C66F0")
bool cSC4LotDeveloper::Write(cIGZOStream &stream)
{
	typedef std::deque<cISC4BuildingOccupant *> BuildingQueue;
	stream.SetUint16(1);
	stream.SetSint32(mVertexCountX);
	stream.SetFloat32(mCitySizeX);
	stream.SetFloat32(mCitySizeZ);
	stream.SetUint32(mNightChangeBuildings.size());
	for (BuildingQueue::const_iterator it = mNightChangeBuildings.begin(), end = mNightChangeBuildings.end(); it != end; ++it)
		SC4WriteGZSerializable(stream, *it);
	stream.SetUint32(BuildingQueue::const_iterator(mNextNightChange) - mNightChangeBuildings.begin());
	stream.SetUint8(mNightMode);
	stream << field_0xA8;
	return !stream.GetError();
}
#pragma code_seg()
