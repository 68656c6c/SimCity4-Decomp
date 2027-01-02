#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cSC4TrafficEffectManager.h"
#include "cRZString.h"
#include "cS3DVector3.h"

extern cISC4City *DAT_00b43cec;
extern const cRZString DAT_00b22940;   // "traffic_accident_2", set by 0x00A728E0

#pragma code_seg(".text$00554040")
cSC4TrafficEffect *cSC4TrafficEffectManager::CreateAccident(cISC4Occupant *occupant, int32_t radius, uint32_t duration)
{
	effects.push_back(cSC4TrafficEffect());
	cSC4TrafficEffect &effect = effects.back();
	effect.timeLeft = duration;
	SC4Rect<int32_t> bounds;
	occupant->GetBoundingCityCells(bounds);
	effect.x = (bounds.left + bounds.right) / 2;
	effect.z = (bounds.bottom + bounds.top) / 2;
	effect.radius = radius;
	UpdateAreas(effect);
	cISC4AutomataControllerManager *controllerManager = DAT_00b43cec->GetAutomataControllerManager();
	cS3DVector3 position;
	occupant->GetPosition(&position);
	effect.hasControllers = controllerManager->AddControllersFromOccupantGroup(DAT_00b22940, occupant, &position.x);
	effect.occupant = occupant;
	return &effect;
}
#pragma code_seg()
