#include "cIGZOStream.h"
#include "cSC4Helicopter.h"

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector3 &vector);   // 0x005DA580

#pragma code_seg(".text$005343C0")
bool cSC4Helicopter::Write(cIGZOStream &stream)
{
	stream.SetUint16(1);   // version
	if (cSC4Aircraft::Write(stream))
		stream << takeOffPosition;
	return !stream.GetError();
}
#pragma code_seg()
