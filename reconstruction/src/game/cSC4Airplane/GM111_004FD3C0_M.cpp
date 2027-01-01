#include "cIGZIStream.h"
#include "cSC4Airplane.h"

cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector);   // 0x005DA550

#pragma code_seg(".text$004FD3C0")
bool cSC4Airplane::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 1)
		return false;
	if (cSC4Aircraft::Read(stream))
	{
		stream >> parkingPosition;
		hasParkingPosition = true;
	}
	return !stream.GetError();
}
#pragma code_seg()
