#include "cRZRandom.h"
#include "cSC4Vehicle.h"

extern cRZRandomSuper DAT_00b21d78;
extern float DAT_00b21cf0;
extern float DAT_00b21cf4;

#pragma code_seg(".text$0055B690")
void cSC4Vehicle::RecalculatePathOffset()
{
	pathOffset = (float)DAT_00b21d78.RandomDoubleRangeUniform(DAT_00b21cf0, DAT_00b21cf4);
}
#pragma code_seg()
