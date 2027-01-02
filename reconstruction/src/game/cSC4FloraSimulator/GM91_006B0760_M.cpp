#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4FloraSimulator.h"

extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006B0760")
void cSC4FloraSimulator::LoadAllStandardFloraTypes()
{
	cIGZPersistResourceManager *resourceManager = gResourceManager_00B43CA8;
	if (resourceManager)
	{
		cIGZPersistResourceKeyList *keys;
		if ((keys = 0, resourceManager->GetAvailableResourceListForType(&keys, 0x6534284a)))
		{
			keys->EnumKeys(AddStaticFloraDataStatic, this);
			keys->Release();
		}
	}
	PostFloraTypesUpdatedMessage();
}
#pragma code_seg()
