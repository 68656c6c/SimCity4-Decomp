#include "cIGZMessageServer2.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cRZMessage2Standard.h"
#include "cRZString.h"
#include "cSC4PoliceSimulator.h"

extern const char *gJailbreakControllerGroup_00B0D3F4;
extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006E1C90")
bool cSC4PoliceSimulator::EndJailbreak(cISC4Occupant *pJail)
{
	if (pJail && IsJail(pJail))
	{
		cISC4AutomataControllerManager *controllerManager = gCity_00B43CEC->GetAutomataControllerManager();
		if (controllerManager)
			controllerManager->RemoveControllersFromOccupantGroup(gJailbreakControllerGroup_00B0D3F4, pJail);
		SC4OccupantList::iterator it = jailbreaks.begin();
		for (; it != jailbreaks.end(); ++it)
		{
			if (pJail == *it)
				break;
		}
		if (it != jailbreaks.end())
		{
			cRZMessage2Standard *message = new cRZMessage2Standard;
			if (message)
				message->AddRef();
			message->SetType(0x2a614892);
			message->SetVoid1(this);
			message->SetIGZUnknown(pJail);
			messageServer->MessagePost(message, false);
			jailbreaks.erase(it);
			pJail->Release();
			message->Release();
		}
	}
	return false;
}
#pragma code_seg()
