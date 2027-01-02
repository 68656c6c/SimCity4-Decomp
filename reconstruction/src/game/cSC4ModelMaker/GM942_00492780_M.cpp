#include "cISC4OccupantManager.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$00492780")
void cSC4ModelMaker::RemoveModelsInappropriateForRotation(int32_t rotation)
{
	SC4OccupantList occupants;
	uint32_t rotationFlag = 1 << rotation;
	occupantManager->GetOccupantsByOccupantManagerCells((std::list<cISC4Occupant *> &)occupants, 0, 0, modelTypes, -1);
	SC4OccupantList::iterator end = occupants.end();
	for (SC4OccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
		if (models && models->GetModelCount() && !(rotationFlag & models->GetRotationsCreatedFor()))
			models->RemoveAll();
		occupant->Release();
	}
}
#pragma code_seg()
