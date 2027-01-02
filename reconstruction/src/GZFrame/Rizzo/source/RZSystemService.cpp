// flags: o1
// cRZSystemService: the framework's base cIGZSystemService implementation
// (vtables 0x00ACF1CC and, for its cRZUnknown base, 0x00ACF1B4). Layout and
// method set follow Scion; methods Scion's sources reproduce exactly are
// linked from Scion, and the trivial ones were folded by the linker with
// identical code elsewhere, so both are only declared here.
#include "cRZUnknown.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"

#pragma code_seg(".text$0091DD53")
cRZSystemService::~cRZSystemService()
{
}

// (the linker kept this body at another class's identical copy; it is
// defined here because the AddRef adjustor thunk jumps to it as well as
// the vtable pointing at it)
#pragma code_seg(".text$009297A0")
uint32_t cRZSystemService::AddRef()
{
	return cRZUnknown::AddRef();
}

#pragma code_seg(".text$0091DD89")
uint32_t cRZSystemService::Release()
{
	return cRZUnknown::Release();
}

#pragma code_seg(".text$0091DD91")
void cRZSystemService::SetServiceRunning(bool running)
{
	this->running = running;
}

#pragma code_seg()
