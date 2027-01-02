#include "cGZPersistResourceKey.h"
#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006ACB30")
bool cSC4FirePlaneDispatchSource::GetDispatchAutomataProperties(const cISC4Occupant *, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &)
{
	unknown2 = 0x4303;
	key.type = 0;
	key.group = 0;
	key.instance = 0;
	unknown4 = 0x11882;
	return true;
}
#pragma code_seg()
