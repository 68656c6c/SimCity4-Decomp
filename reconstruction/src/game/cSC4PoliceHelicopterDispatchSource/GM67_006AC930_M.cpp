#include "cIGZOStream.h"
#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006AC930")
bool cSC4FirePlaneDispatchSource::Write(cIGZOStream &stream)
{
	stream.SetUint16(1);
	stream << stations;
	stream.SetUint32(nextCallNumber);
	return !stream.GetError();
}
#pragma code_seg()
