#include "cIGZOStream.h"
#include "cSC4Aircraft.h"

#pragma code_seg(".text$004FB060")
bool cSC4Aircraft::Write(cIGZOStream &stream)
{
	stream.SetUint16(1);   // version
	return cSC4Automaton::Write(stream);
}
#pragma code_seg()
