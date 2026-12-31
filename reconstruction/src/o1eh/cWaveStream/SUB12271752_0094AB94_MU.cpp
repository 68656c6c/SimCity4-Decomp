// flags: o1 eh
// The class factory of cWaveStream (class 0x3CEC2B47, name inferred, see WaveStreamDtor.cpp), used by the
// director 0x1CEC20BE. In a source of its own: the linker folded its exception handler with that of
// CreateWinList (0x0094A4A6, COMDirector1CEC20BE_A.cpp), so every handler section here is a duplicate.
#include "gzcom.h"
#include "cWaveStream.h"

#pragma code_seg(".text$0094AB94")
cIGZUnknown *CreateWaveStream_0094AB94()
{
	return new cWaveStream;
}
#pragma code_seg()
