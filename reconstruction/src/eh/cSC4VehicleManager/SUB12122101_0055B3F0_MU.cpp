// flags: eh
#include "cSC4AutomataManager.h"

class cSC4VehicleManager_0055B3F0 : public cSC4AutomataManager
{
public:
	virtual bool DoMessage(cIGZMessage2 *message);
};

#pragma code_seg(".text$0055B3F0")
bool cSC4VehicleManager_0055B3F0::DoMessage(cIGZMessage2 *message)
{
    if (cSC4AutomataManager::DoMessage(message))
        return true;
    else if (message == 0)
        return false;
    return false;
}
#pragma code_seg()
