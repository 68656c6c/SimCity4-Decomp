#include "cIGZIStream.h"
#include "cSC4Helicopter.h"

cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector);   // 0x005DA550

#pragma code_seg(".text$00534400")
bool cSC4Helicopter::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 1)
		return false;
	if (cSC4Aircraft::Read(stream))
	{
		stream >> takeOffPosition;
		hasTakeOffPosition = true;
	}
	return !stream.GetError();
}
#pragma code_seg()
