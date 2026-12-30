// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg(".text$009A5CD7")
void cGZWinGrid::Finalize()
{
	Shutdown();
	delete this;
}
#pragma code_seg()
