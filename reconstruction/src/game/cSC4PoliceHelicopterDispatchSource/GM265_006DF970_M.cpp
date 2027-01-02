#include "cIGZIStream.h"
#include "cSC4PoliceHelicopterDispatchSource.h"

#pragma code_seg(".text$006DF970")
bool cSC4PoliceHelicopterDispatchSource::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 1)
		return false;
	stream >> stations;
	stream.GetUint32(nextCallNumber);
	return !stream.GetError();
}
#pragma code_seg()
