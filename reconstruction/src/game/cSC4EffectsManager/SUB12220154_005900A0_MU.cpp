#include "cSC4EffectsManager.h"
#include "cIGZMessageServer2.h"
#include "SC4ViewUtilities.h"

extern SC4ViewUtilities *gViewUtilities_005900A0;   // 0x00B43DD8
extern cIGZMessageServer2 *gMessageServer_005900A0;   // 0x00B43CCC

#pragma code_seg(".text$005900A0")
void cSC4EffectsManager::EndCollection()
{
	cSC4EffectsCollection::EndCollection();
	globalParams.camera = cameraParams;
	float position = (float)gViewUtilities_005900A0->zoom * 0.25f;
	globalParams.cameraScale = globalParams.camera.ScaleAt(position);
	for (unsigned i = 0; i < effectBindings.size(); i++)
	{
		const cEffectBinding &binding = effectBindings[i];
		std::pair<cNameMap::iterator, cNameMap::iterator> range = effectNames.equal_range(effectBindings[i].name);
		for (cNameMap::iterator it = range.first; it != range.second; ++it)
			effectsByKey.insert(std::hash_map<cEffectKey, int, cEffectKeyHash>::value_type(binding.key, (*it).second));
	}
	for (unsigned i = 0; i < messageTriggers.size(); i++)
		triggersByMessage[messageTriggers[i].messageID] = i;
	cIGZMessageServer2 *server = gMessageServer_005900A0;
	if (server)
	{
		for (unsigned i = 0; i < messageTriggers.size(); i++)
			server->AddNotification(this, messageTriggers[i].messageID);
	}
}
#pragma code_seg()
