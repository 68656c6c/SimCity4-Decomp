#include "cSC4PathInfo.h"

#pragma code_seg(".text$00540910")
cISC4PathInfo *cSC4PathInfo::Clone()
{
	cSC4PathInfo *copy = new cSC4PathInfo(*this);
	copy->AddRef();
	return copy;
}
#pragma code_seg()
