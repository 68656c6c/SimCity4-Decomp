#include "RZNodePool.h"
extern cNodePool DAT_00b0a86c;
#pragma code_seg(".text$005DECF0")
void *__cdecl G67New_005DECF0(unsigned size)
{
	return TakePoolBlock(DAT_00b0a86c);
}
#pragma code_seg()
