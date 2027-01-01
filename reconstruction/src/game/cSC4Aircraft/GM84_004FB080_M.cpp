#include "cIGZIStream.h"
#include "cSC4Aircraft.h"

#pragma code_seg(".text$004FB080")
bool cSC4Aircraft::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 1)
		return false;
	return cSC4Automaton::Read(stream);
}
#pragma code_seg()
