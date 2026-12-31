#include "RZNodePool.h"
extern cNodePool DAT_00b07f1c;
#pragma code_seg(".text$00458A60")
void *__cdecl G67New_00458A60(unsigned size)
{
	return TakePoolBlock(DAT_00b07f1c);
}
#pragma code_seg()
