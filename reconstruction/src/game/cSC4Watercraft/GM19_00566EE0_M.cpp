#include "cIGZOStream.h"
#include "cSC4Watercraft.h"

#pragma code_seg(".text$00566EE0")
bool cSC4Watercraft::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);   // version
	return cSC4Automaton::Write(stream);
}
#pragma code_seg()
