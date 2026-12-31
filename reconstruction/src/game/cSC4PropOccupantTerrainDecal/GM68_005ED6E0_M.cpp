#include "RZNodePool.h"
extern cNodePool DAT_00b0a8f0;
#pragma code_seg(".text$005ED6E0")
void *__cdecl G68New_005ED6E0(unsigned size)
{
	return TakePoolBlock(DAT_00b0a8f0);
}
#pragma code_seg()
