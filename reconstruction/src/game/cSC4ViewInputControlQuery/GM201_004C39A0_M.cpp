#include "cISC4Occupant.h"
#include "cISC4NetworkOccupant.h"

#pragma code_seg(".text$004C39A0")
bool __stdcall IsQueryable_004C39A0(cISC4Occupant *occupant)
{
	uint32_t type = occupant->GetType();
	switch (type)
	{
	case 0x278128a0:
		return true;
	case 0xc772bf98:
	{
		cISC4NetworkOccupant *network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			bool result = false;
			if (network->IsOfType(0) || network->IsOfType(1) || network->IsOfType(2) || network->IsOfType(3)
				|| network->IsOfType(6) || network->IsOfType(7) || network->IsOfType(8) || network->IsOfType(9)
				|| network->IsOfType(12) || network->IsOfType(10) || network->IsOfType(11))
				result = true;
			network->Release();
			return result;
		}
	}
	}
	return false;
}
#pragma code_seg()
