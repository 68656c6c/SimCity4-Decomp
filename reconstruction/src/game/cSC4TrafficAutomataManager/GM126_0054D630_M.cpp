#include "cSC4TrafficAutomataManager.h"
#include "cISC4AutomataControllerManager.h"

#pragma code_seg(".text$0054D630")
float cSC4TrafficAutomataManager::GetCommotionMultiplier(cISC4NetworkOccupant *occupant, int32_t layer)
{
	if (!field_0xa3d)
		return 1.0f;
	float multiplier = 1.0f - controllerManager->GetCompositeAttractionCommotion(occupant) * 0.01f;
	if (multiplier < 0.0f)
		return 0.0f;
	if (multiplier > 0.5f)
		return 0.5f;
	return multiplier;
}
#pragma code_seg()
