#include "cISC4BuildingOccupant.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4PropOccupant.h"
#include "cSC4ModelMaker.h"

class cSC4LotRetainingWallOccupant
{
public:
	static bool AddRetainingWallModels(cISC4Occupant *occupant, bool, bool);   // 0x005E3750
};

#pragma code_seg(".text$00494390")
bool cSC4ModelMaker::AddModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType, bool visible)
{
	bool result = false;
	SC4Rect<int32_t> cells;
	occupant->GetBoundingCityCells(cells);
	bool isNear = cells.Intersects(modelLoadRect);
	if (!isNear)
		return false;
	uint32_t zoomLevels = 1 << zoom;
	uint32_t rotations = 1 << rotation;
	cISC43DPlaceableObject *models = occupant->GetOrCreatePlaceableObject();
	if (models)
		models->AddRef();
	switch (occupantType)
	{
	case 0x2890d4de:
		result = LoadNetworkModels(occupant, zoom, rotation);
		CreateOccupantShadow(occupant, zoom, rotation);
		ApplyLotStateEffect(occupant, 0x2890d4de, 0, 0);
		break;
	case 0x68fd0c69:
		result = LoadFoundationModels(occupant, zoom, rotation, occupantType);
		if (result)
		{
			uint32_t condition;
			if (GetOccupantLotCondition(occupant, condition))
				ApplyStateEffectToModels(occupant, 0x68fd0c69, condition, 0);
			if (!cSC4ModelMakerUtility::FoundationOccupantUsesBuildingStyleModels(occupant))
			{
				zoomLevels = allZoomLevels;
				rotations = allRotations;
			}
		}
		break;
	case 0x278128a0:
		result = LoadBuildingModels(occupant, zoom, rotation, 0x278128a0);
		if (result)
		{
			cISC4BuildingOccupant *building;
			if (occupant->QueryInterface(0x87dda3a9, (void **)&building))
			{
				DoBuildingCompletionChanged(building);
				building->Release();
			}
			uint32_t condition;
			if (GetOccupantLotCondition(occupant, condition))
				result = ApplyLotStateEffect(occupant, 0x278128a0, condition, 0);
		}
		break;
	case 0x497f6d9d:
		result = LoadLotBaseTextureModels(occupant, zoom, rotation, 0x497f6d9d);
		zoomLevels = allZoomLevels;
		rotations = allRotations;
		break;
	case 0x6a11bd2b:
		result = LoadModelsCommon(occupant, zoom, rotation, 0x6a11bd2b);
		break;
	case 0x895d1169:
		result = cSC4LotRetainingWallOccupant::AddRetainingWallModels(occupant, true, false);
		zoomLevels = allZoomLevels;
		rotations = allRotations;
		break;
	case 0x74758926:
		result = LoadBuildingModels(occupant, zoom, rotation, 0x74758926);
		break;
	case 0x2a183167:
	case 0x8a13918a:
		result = LoadUndergroundConnectionModels(occupant, zoom, rotation);
		ApplyLotStateEffect(occupant, occupantType, 0, 0);
		break;
	case 0xc772bf98:
	{
		result = LoadNetworkModels(occupant, zoom, rotation);
		ApplyLotStateEffect(occupant, 0xc772bf98, 0, 0);
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()) && !network->HasViewDependentModel())
		{
			zoomLevels = allZoomLevels;
			rotations = allRotations;
		}
		break;
	}
	case 0xa823821e:
	{
		result = LoadPropModels(occupant, zoom, rotation, 0xa823821e);
		cISC4PropOccupant *prop;
		if (occupant->QueryInterface(0xe9793a65, (void **)&prop))
		{
			if (prop->GetPropUsage() == 2)
			{
				uint32_t condition;
				if (GetOccupantLotCondition(occupant, condition))
					result = ApplyLotStateEffect(occupant, 0xa823821e, condition, 0);
			}
			prop->Release();
		}
		if (!cSC4ModelMakerUtility::OccupantUsesBuildingStyleModels(occupant))
		{
			zoomLevels = allZoomLevels;
			rotations = allRotations;
		}
		break;
	}
	}
	if (visible && occupant->IsFlagSet(4) && viewFilter->IsOccupantIncluded(occupant))
	{
		if (!changesManyModels && terrainHidingTypes->IsOccupantTypeIncluded(occupantType))
			DoTerrainHidingForOccupantCells(occupant, occupantType, true);
		models->SetVisibility(true);
		animationCoordinator->SetOccupantAnimation(occupant, true);
	}
	if (occupant->GetHighlight())
		DoOccupantHilighted(occupant, 0, occupant->GetHighlight());
	models->SetZoomLevelsCreatedFor(zoomLevels);
	models->SetRotationsCreatedFor(rotations);
	models->Release();
	return result;
}
#pragma code_seg()
