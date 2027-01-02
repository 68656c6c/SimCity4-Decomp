// cSC4AutomataControllerManager_00517880::RemoveController
#include <algorithm>
#include <hash_map>
#include <list>
#include "gzcom.h"
#include "cIGZMessageServer2.h"
#include "cISC4AutomataController.h"
#include "cRZMessage2Standard.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer_00517880;   // 0x00B43CCC

class cSC4ControllerGrid_00517880
{
public:
	void RemoveController(cISC4AutomataController *controller);   // 0x005171D0
	char data[0x58 - 0x1c];
};

class cSC4AutomataControllerManager_00517880
{
public:
	virtual bool RemoveController(cISC4AutomataController *controller);
	typedef std::list<cISC4AutomataController *> ControllerList_00517880;
	typedef std::hash_map<unsigned long, ControllerList_00517880> ControllerMap_00517880;
	char pad_0x04[0x1c - 4];
	cSC4ControllerGrid_00517880 grid;      // +0x1C
	ControllerMap_00517880 controllers;    // +0x58
};

#pragma code_seg(".text$00517880")
bool cSC4AutomataControllerManager_00517880::RemoveController(cISC4AutomataController *controller)
{
	bool removed = false;
	if (controller)
	{
		ControllerMap_00517880::iterator group;
		for (group = controllers.begin(); group != controllers.end(); ++group)
		{
			ControllerList_00517880 &members = (*group).second;
			ControllerList_00517880::iterator found = std::find(members.begin(), members.end(), controller);
			if (found != members.end())
			{
				removed = true;
				members.erase(found);

				cIGZMessageServer2 *server = gMessageServer_00517880;
				cRZMessage2Standard *message = new cRZMessage2Standard;
				message->AddRef();
				message->SetType(kSC4MessageRemoveAutomataController);
				message->SetVoid1(controller);
				server->MessageSend(message);
				message->Release();

				grid.RemoveController(controller);
				controller->Shutdown();
				controller->Release();
			}
		}
	}
	return removed;
}
#pragma code_seg()
