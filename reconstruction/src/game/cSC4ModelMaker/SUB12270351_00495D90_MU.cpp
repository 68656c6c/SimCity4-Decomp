#include "cISC4OccupantManager.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$00495D90")
void cSC4ModelMaker::DoViewTranslationChange()
{
	if (mouseScrolling)
		return;
	canUnloadModels = true;
	if (usesBackgroundLoader && !saving)
	{
		if (backgroundLoadActive)
		{
			UpdateFocusOfBackgroundLoad();
			return;
		}
		backgroundLoader->StartLoadingForZoomAndRotation(newZoom, newRotation, modelLoadRect, viewCenter);
		lastLoadCenter = viewCenter;
		backgroundLoadActive = true;
		return;
	}
	SC4OccupantList occupants;
	SC4Point<int32_t> from;
	from.x = modelLoadRect.left;
	from.y = modelLoadRect.top;
	SC4Point<int32_t> to;
	to.x = modelLoadRect.right;
	to.y = modelLoadRect.bottom;
	occupantManager->GetOccupantsByOccupantManagerCells((std::list<cISC4Occupant *> &)occupants, &from.x, &to.x, modelTypes, -1);
	if (!occupants.empty())
	{
		SC4OccupantList::iterator end = occupants.end();
		for (SC4OccupantList::iterator it = occupants.begin(); it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			LoadOccupantModelsForZoomAndRotation(occupant, newZoom, newRotation);
			occupant->Release();
		}
	}
}
#pragma code_seg()
