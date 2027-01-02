#include "cIGZMessage2Standard.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4ProtectionSimulator.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$006F62C0")
bool cSC4ProtectionSimulator::DoMessage(cIGZMessage2 *pMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(pMessage);
	switch (message->GetType())
	{
	case 0x8dac3e7:
	{
		uint32_t departmentID = departmentBudget->GetDepartmentID();
		if (message->GetData2() == departmentID)
		{
			if (!stations.empty())
				UpdateUnadjustedProtectionGrid();
		}
		return true;
	}
	case 0x66956810:
		return true;
	case kSC4MessageSimNewDay:
	{
		uint32_t date = message->GetData1();
		DoDailySimulation(date);
		return true;
	}
	case kSC4MessageSimNewMonth:
		DoMonthlySimulation();
		return true;
	case 0x894671f6:
		if (message->GetData1() == ProtectionGetDispatchType())
			DoDispatchEnd(message->GetData2());
		return true;
	case kSC4MessageInsertOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantInserted(occupant);
		return true;
	}
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantRemoved(occupant);
		return true;
	}
	case kSC4MessageBuildingOccupantStateChange:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantChanged(occupant);
		return true;
	}
	case 0xe94671eb:
		if (message->GetData1() == ProtectionGetDispatchType())
			message->GetData2();
		return true;
	case 0xe94671ec:
		if (message->GetData1() == ProtectionGetDispatchType())
			DoDispatchActivated(message->GetData2(), true);
		return true;
	case 0xe94671ed:
		if (message->GetData1() == ProtectionGetDispatchType())
			DoDispatchActivated(message->GetData2(), false);
		return true;
	}
	return false;
}
#pragma code_seg()
