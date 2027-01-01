#include "cIGZOStream.h"
#include "cSC4Airplane.h"

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector3 &vector);   // 0x005DA580

#pragma code_seg(".text$004FD380")
bool cSC4Airplane::Write(cIGZOStream &stream)
{
	stream.SetUint16(1);   // version
	if (cSC4Aircraft::Write(stream))
		stream << parkingPosition;
	return !stream.GetError();
}
#pragma code_seg()
