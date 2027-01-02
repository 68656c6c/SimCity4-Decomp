#include "cSC4PowerPoleOccupant.h"
#include "SC4LoadSave.h"
#include "cIGZOStream.h"

#pragma code_seg(".text$0064A310")
bool cSC4PowerLineOccupant::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	if (cSC4Occupant::Write(stream))
	{
		stream.SetFloat32(position.x);
		stream.SetFloat32(position.y);
		stream.SetFloat32(position.z);
		stream.SetSint32(cellX);
		stream.SetSint32(cellZ);
		stream << isPrimary;
		SC4WriteGZSerializable(stream, poles[0]);
		SC4WriteGZSerializable(stream, poles[1]);
	}
	return !stream.GetError();
}
#pragma code_seg()
