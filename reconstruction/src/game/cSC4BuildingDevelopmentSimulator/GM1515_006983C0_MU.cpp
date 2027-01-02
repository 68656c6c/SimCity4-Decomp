#include <hash_map>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4LotRetainingWallOccupant.h"
#include "cISC4Occupant.h"
#include "cISCResExemplar.h"
#include "cRZAutoRefCount.h"
#include "cSCPropertyHolder.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern std::hash_map<unsigned long, cGZPersistResourceKey> g_wallKeys_B485CC_006983C0;   // mLotRetainingWallKeyMap

#pragma code_seg(".text$006983C0")
bool cSC4BuildingDevelopmentSimulator::LoadLotRetainingWallProperties(cISC4LotRetainingWallOccupant *wall, uint32_t type)
{
	bool loaded = false;
	cISC4Occupant *occupant = wall->AsOccupant();
	occupant->AsPropertyHolder();
	cRZAutoRefCount<cISCExemplarPropertyHolder> holder;
	occupant->QueryInterface(0x0ac2b5f7, holder.AsPPVoid());
	if (type == 0)
		type = wall->GetRetainingWallType();
	std::hash_map<unsigned long, cGZPersistResourceKey>::iterator it = g_wallKeys_B485CC_006983C0.find(type);
	if (it != g_wallKeys_B485CC_006983C0.end()) {
		cISCResExemplar *exemplar;
		if (resourceManager->GetResource((*it).second, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
			holder->SetResExemplar(exemplar);
			exemplar->Release();
			loaded = true;
		}
	}
	return loaded;
}
#pragma code_seg()
