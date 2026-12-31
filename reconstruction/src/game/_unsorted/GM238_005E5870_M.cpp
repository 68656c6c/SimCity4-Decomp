#include "RZNodePool.h"
#pragma code_seg(".text$005E5870")
sPoolPage<1024, 63> *F238_005E5870()
{
	return NewPoolPage<1024, 63>(0x10);
}
#pragma code_seg()
