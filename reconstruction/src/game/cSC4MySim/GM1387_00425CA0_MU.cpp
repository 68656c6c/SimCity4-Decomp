#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cSC4MySim.h"

extern cISC4City *gCity;               // 0x00B43CEC
extern cISC4LotManager *gLotManager;   // 0x00B43D08

// the filter that accepts a building in which a Sim can live, 0x10 bytes
class cSimResidenceFilter_00425CA0 : public cIGZUnknown
{
public:
	cSimResidenceFilter_00425CA0(bool unknown);              // 0x00424AB0
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);  // slot 3

	char pad_0x04[0x10 - 0x04];
};

#pragma code_seg(".text$00425CA0")
// Can the Sim move into this building? Not when it or another Sim of the player lives there, and if wanted only when its wealth is that of the Sim.
bool cSC4MySim::TestForResidence(cISC4BuildingOccupant *residence, bool useFilter, bool checkWealth)
{
	cISC4MySimAgentSimulator *simulator = gCity->GetMySimAgentSimulator();
	if (residence == mResidence)
		return false;
	cISC4LotManager *lotManager = gLotManager;
	cISC4Lot *lot = lotManager->GetOccupantLot(residence->AsOccupant());
	if (checkWealth && lot && lot->GetOccupantWealth() != mWealth)
		return false;
	if (simulator->MySimLivesHere(residence))
		return false;
	if (useFilter)
	{
		cSimResidenceFilter_00425CA0 *filter = new cSimResidenceFilter_00425CA0(true);
		if (filter)
			filter->AddRef();
		bool canLiveThere = filter->IsOccupantIncluded(residence->AsOccupant());
		filter->Release();
		return canLiveThere;
	}
	return true;
}
#pragma code_seg()
