#include "cIGZIStream.h"
#include "cSC4Watercraft.h"

#pragma code_seg(".text$00566F00")
bool cSC4Watercraft::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	return cSC4Automaton::Read(stream);
}
#pragma code_seg()
