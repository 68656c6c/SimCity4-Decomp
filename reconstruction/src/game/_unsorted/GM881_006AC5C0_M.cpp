#include "cIGZMessage2Standard.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$006AC5C0")
bool cSC4FirePlaneDispatchSource::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *standardMessage = static_cast<cIGZMessage2Standard *>(message);
	switch (standardMessage->GetType())
	{
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = (cISC4Occupant *)standardMessage->GetVoid1();
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantRemoved(occupant);
		return true;
	}
	case kSC4MessageInsertOccupant:
	{
		cISC4Occupant *occupant = (cISC4Occupant *)standardMessage->GetVoid1();
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantInserted(occupant);
		return true;
	}
	case 0x894671f6:
		if (standardMessage->GetData1() == dispatchType)
			DoDispatchEnd(standardMessage->GetData2());
		return true;
	case 0xe94671eb:
		if (standardMessage->GetData1() == dispatchType)
			DoDispatchBegin(standardMessage->GetData2());
		return true;
	case 0xe94671ed:
		if (standardMessage->GetData1() == dispatchType)
			DoDispatchActivated(standardMessage->GetData2(), false);
		return true;
	case 0xe94671ec:
		if (standardMessage->GetData1() == dispatchType)
			DoDispatchActivated(standardMessage->GetData2(), true);
		return true;
	}
	return false;
}
#pragma code_seg()
