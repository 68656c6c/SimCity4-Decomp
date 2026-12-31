// flags: o1 eh
// cWaveStream::SetName (class name inferred; 0x1104 bytes, vtable 0x00AD4ED8, see WaveStreamDtor.cpp):
// a wave file stream. A new name closes the old file's state and opens the new one.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cWaveStream.h"

class cMp3Decoder_0094AEAE;

#pragma code_seg(".text$0094AEAE")
bool cWaveStream::SetName(const char *n)
{
	ClearFlag();
	name.std::string::operator=(cRZString(n));
	return Open();
}

#pragma code_seg()
