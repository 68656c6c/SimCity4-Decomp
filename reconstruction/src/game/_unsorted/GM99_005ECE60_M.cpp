#include "RZNodePool.h"
extern cNodePool DAT_00b0a8e4;
#pragma code_seg(".text$005ECE60")
void *__cdecl G99New_005ECE60(unsigned size)
{
	return TakePoolBlock(DAT_00b0a8e4);
}
#pragma code_seg()
