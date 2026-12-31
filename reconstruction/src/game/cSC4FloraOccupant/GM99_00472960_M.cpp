#include "RZNodePool.h"
extern cNodePool DAT_00b07fc8;
#pragma code_seg(".text$00472960")
void *__cdecl G99New_00472960(unsigned size)
{
	return TakePoolBlock(DAT_00b07fc8);
}
#pragma code_seg()
