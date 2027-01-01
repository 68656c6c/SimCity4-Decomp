#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationManager.h"
#include "cSC4WinLotConfigurationEditor.h"

extern cISC4LotConfigurationManager *DAT_00b43d18_0047BAD0;

#pragma code_seg(".text$0047BAD0")
bool cSC4WinLotConfigurationEditor::GetIdentityInfoForLotConfigurationType(uint32_t type, cSC4LotConfigurationIdentityInfo &info)
{
	cGZPersistResourceKey key(0x6534284a, 0x67cd5fa1, type);
	if (DAT_00b43d18_0047BAD0)
	{
		cISC4LotConfiguration *configuration = DAT_00b43d18_0047BAD0->GetLotConfiguration(type);
		if (configuration)
		{
			key.instance = configuration->GetID();
			key.type = 0x6534284a;
			key.group = 0xa8fbd372;
			return GetIdentityInfoForLotConfigurationExemplarKey(key, info);
		}
	}
	return false;
}
#pragma code_seg()
