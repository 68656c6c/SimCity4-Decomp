#include "cSC4EffectsManager.h"
#include "cIGZMessageServer2.h"

extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$0058F690")
void cSC4EffectsManager::BeginCollection()
{
	cIGZMessageServer2 *server = DAT_00b43ccc;
	if (server)
	{
		for (unsigned i = 0; i < messageTriggers.size(); i++)
			server->RemoveNotification(this, messageTriggers[i].messageID);
	}
	effectsByKey.clear();
	triggersByMessage.clear();
	cSC4EffectsCollection::BeginCollection();
}
#pragma code_seg()
