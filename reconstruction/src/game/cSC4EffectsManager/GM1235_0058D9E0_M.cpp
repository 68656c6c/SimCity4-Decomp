#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058D9E0")
bool cSC4EffectsManager::QueryInterface(uint32_t iid, void **object)
{
	switch (iid)
	{
	case 0x452294aa:
		*object = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 1:
		*object = static_cast<cISC4EffectsManager *>(this);
		AddRef();
		return true;
	case 0xc97cf5cd:
		*object = static_cast<cISC4EffectsManager *>(this);
		AddRef();
		return true;
	case 0xc97cf5ce:
		*object = static_cast<cSC4EffectsCollection *>(this);
		AddRef();
		return true;
	case 0x0a5eaa1a:
		if (effectMaps)
			return static_cast<cISC4EffectMaps *>(effectMaps)->QueryInterface(0x0a5eaa1a, object);
		break;
	}
	return false;
}
#pragma code_seg()
