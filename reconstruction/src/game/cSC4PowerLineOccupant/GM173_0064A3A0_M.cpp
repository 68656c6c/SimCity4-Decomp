#include "cSC4PowerPoleOccupant.h"
#include "SC4LoadSave.h"
#include "cIGZIStream.h"

#pragma code_seg(".text$0064A3A0")
bool cSC4PowerLineOccupant::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	if (cSC4Occupant::Read(stream))
	{
		stream.GetFloat32(position.x);
		stream.GetFloat32(position.y);
		stream.GetFloat32(position.z);
		int32_t cell;
		stream.GetSint32(cell);
		cellX = cell;
		stream.GetSint32(cell);
		cellZ = cell;
		stream >> isPrimary;
		SC4ReadGZSerializable(stream, 0xa8c86142, reinterpret_cast<void **>(&poles[0]), false);
		SC4ReadGZSerializable(stream, 0xa8c86142, reinterpret_cast<void **>(&poles[1]), false);
	}
	return !stream.GetError();
}
#pragma code_seg()
