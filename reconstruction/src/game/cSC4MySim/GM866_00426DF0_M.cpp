#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cISC4PropManager.h"
#include "cSC4MySim.h"

extern cISC4PropManager *DAT_00b43d10;
extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$00426DF0")
// A sound of the Sim is a prop at its residence.
void cSC4MySim::PlayHomeSound(uint32_t soundID)
{
	if (RequestToPlaySound())
	{
		RemoveHomeSound();
		cISC4PropManager *propManager = DAT_00b43d10;
		cGZPersistResourceKey key(0x6534284a, 0xc977c536, soundID);
		if (propManager->CreateGenericProp(key, *(cISC4PropOccupant **)mHomeSound.AsPPVoid()))
		{
			mHomeSound->AsOccupant()->SetPosition(&mResidencePosition);
			gCity->GetOccupantManager()->InsertOccupant(mHomeSound->AsOccupant(), 0);
		}
	}
}
#pragma code_seg()
