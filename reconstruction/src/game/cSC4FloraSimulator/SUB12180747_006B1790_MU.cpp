#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cSC4FloraSimulator.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$006B1790")
bool cSC4FloraSimulator::KillFloraOccupant(cISC4Occupant *occupant)
{
	cRZAutoRefCount<cISC4FloraOccupant> flora;
	if (!occupant->QueryInterface(0xc83dd057, (void **)&flora.p))
		return false;
	if (!occupant->IsFlagSet(1))
		return false;
	if (flora->GetState() != 3)
	{
		flora->SetState(3);
		flora->SetFloraType(0x29cff3cb);
		flora->SetStaticFloraData(GetStaticFloraData(0x29cff3cb));
		occupant->PostOccupantMessage(kSC4MessageChangeOccupant, false);
		occupant->AddRef();
		deadOccupants.push_back(occupant);
	}
	return true;
}
#pragma code_seg()
