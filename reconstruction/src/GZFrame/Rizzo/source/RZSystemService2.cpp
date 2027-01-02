// flags: o1
// cRZSystemService: the framework's base cIGZSystemService implementation
// (vtables 0x00ACF1CC and, for its cRZUnknown base, 0x00ACF1B4). Layout and
// method set follow Scion; methods Scion's sources reproduce exactly are
// linked from Scion, and the trivial ones were folded by the linker with
// identical code elsewhere, so both are only declared here.
#include "cRZUnknown.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"

#pragma code_seg(".text$0091DDCF")
cRZSystemService::cRZSystemService(uint32_t id, int32_t priority, int32_t tickPriority)
	: serviceId(id), servicePriority(priority), tickPriority(tickPriority), running(false)
{
}

#pragma code_seg(".text$0091DE0F")
cRZSystemService::cRZSystemService(uint32_t id, int32_t priority)
	: serviceId(id), servicePriority(priority), tickPriority(priority), running(false)
{
}

#pragma code_seg()
