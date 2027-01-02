#include <algorithm>
#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cRZMessage2Standard.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E1570")
void cSC4PoliceSimulator::DoOccupantRemoved(cISC4Occupant *occupant)
{
	if (occupant->GetType() != 0x278128a0)
		return;

	SC4OccupantList::iterator fundedJail = std::find(fundedJails.begin(), fundedJails.end(), occupant);
	if (fundedJail != fundedJails.end())
	{
		(*fundedJail)->Release();
		fundedJails.erase(fundedJail);
	}
	SC4OccupantList::iterator jail = std::find(jails.begin(), jails.end(), occupant);
	if (jail != jails.end())
	{
		occupant->AddRef();
		(*jail)->Release();
		jails.erase(jail);
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		cISC4BudgetSimulator::BudgetItem item;
		if (budgetSimulator->GetBudgetItemForPurpose(properties, 0xea56768a, item))
			budgetSimulator->GetDepartmentBudget(item.department)->RemoveLocallyFundedObject(properties, 0xea56768a);
		RecalculateCriminalStatistics();
		occupant->Release();
	}
	cSC4ProtectionSimulator::DoOccupantRemoved(occupant);
	if (IsPoliceStation(occupant))
	{
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xa949569a);
		message->SetIGZUnknown(static_cast<cISC4PoliceSimulator *>(this));
		messageServer->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()
