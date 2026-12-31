#include "RZNodePool.h"
extern cNodePool DAT_00b09428;
#pragma code_seg(".text$00477320")
void *__cdecl G68New_00477320(unsigned size)
{
	return TakePoolBlock(DAT_00b09428);
}
#pragma code_seg()
