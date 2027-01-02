#include "cSC4Lot.h"
#include "RZNodePool.h"

extern cNodePool DAT_00b0d3ac;

// the same function as 0x006BF430, expanded here
inline void *cSC4Lot::operator new(size_t size)
{
	return TakePoolBlock(DAT_00b0d3ac);
}

#pragma code_seg(".text$006C2FC0")
// creates the lot for the class factory
cIGZUnknown *G74K_Create_006C2FC0()
{
	return static_cast<cISC4Lot *>(new cSC4Lot);
}
#pragma code_seg()
