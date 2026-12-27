// flags: o1 eh
// The class factory of cWaveStream (class 0x3CEC2B47, name inferred, see WaveStreamDtor.cpp), used by the
// director 0x1CEC20BE. In a source of its own: the linker folded its exception handler with that of
// CreateWinList (0x0094A4A6, COMDirector1CEC20BE_A.cpp), so every handler section here is a duplicate.
#include "gzcom.h"

class cWaveStream_0094AB94 : public cIGZUnknown
{
public:
	cWaveStream_0094AB94();   // 0x0094A4D8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

private:
	uint8_t data[0x1104 - 4];
};

#pragma code_seg(".text$0094AB94")
cIGZUnknown *CreateWaveStream_0094AB94()
{
	return new cWaveStream_0094AB94;
}
#pragma code_seg()
