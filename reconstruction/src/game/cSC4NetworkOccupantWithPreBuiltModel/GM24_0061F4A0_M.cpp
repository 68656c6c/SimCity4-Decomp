#include "cSC4NetworkOccupant.h"

#pragma code_seg()
#pragma code_seg(".text$0061F4A0")
void cSC4NetworkOccupantWithPreBuiltModel::SetLit(bool lit)
{
	cSC4NetworkOccupant::SetLit(lit);
	UpdateShadow(true);
}
#pragma code_seg()
