#include <math.h>
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISC4VisualEffect.h"
#include "cRZString.h"
#include "cSC4Watercraft.h"

extern const float g_one_b0a18c_0056DE40;   // 1.0f
extern cISC4City *g_b43cec_0056DE40;
extern cIGZMessageServer2 *g_b43ccc_0056DE40;

// sqrt takes a float in Length(), so it is the float overload of <math.h>; with a plain double sqrt the last push and mov ecx
// (0x0056E27A) come three stores later. The matched 0x005A9FF0 needs a float version for the same Length() too.
__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = g_one_b0a18c_0056DE40 / vector.Length();
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

#pragma code_seg(".text$0056DE40")
bool cSC4Watercraft::Init()
{
	if (!IsInitialized())
	{
		cSC4Automaton::Init();
		LoadDriveParameters();
		towedBoat.AsPPVoid();   // releases it
		towingBoat.AsPPVoid();
		cISC4EffectsManager *effectsManager = g_b43cec_0056DE40->GetEffectsManager();
		cRZString cloudName("SMLmushroomcloud");
		cRZString groundingName("boat_grounding");
		cRZString splashName("boat_splash");
		cRZString ropeThrowName("tugropethrow");
		cRZString ropeConnectionName("tugropeconnection");
		cRZString waterskiName("waterski");
		effectsManager->CreateVisualEffect(cloudName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(cloudEffect.AsPPVoid()));
		effectsManager->CreateVisualEffect(groundingName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(groundingEffect.AsPPVoid()));
		effectsManager->CreateVisualEffect(splashName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(splashEffect.AsPPVoid()));
		effectsManager->CreateVisualEffect(ropeThrowName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(ropeThrowEffect.AsPPVoid()));
		effectsManager->CreateVisualEffect(ropeConnectionName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(ropeEffect.AsPPVoid()));
		effectsManager->CreateVisualEffect(waterskiName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(waterskiEffect.AsPPVoid()));
		SetAutomataFlag(0x8000, true);
		SetAutomataFlag(0x2000, true);
		SetAutomataFlag(0x20000, true);
		SetAutomataFlag(4, true);
		if (g_b43ccc_0056DE40)
			g_b43ccc_0056DE40->AddNotification(this, 0xac400a31);
		isThrowingRope = false;
		stations[0].active = false;
		stations[0].station.AsPPVoid();
		stations[1].active = false;
		stations[1].station.AsPPVoid();
		currentRoute.active = false;
		currentRoute.station.AsPPVoid();
		travelPoints.clear();
		driveDirection = kDriveNone;
		isDocking = false;
		isQueueing = false;
		isNearDock = false;
		isTurningToNext = false;
		showsCloud = false;
		wasTowed = false;
		isAdrift = false;
		usesNbrRoute = false;
		nbrPier.AsPPVoid();
		maxAge = 0;
		age = 0;
		stillTime = 0;
		backwardTime = 0;
		speed = 0;
		field_0x2e4 = 0;
		steering = 0;
		crashTime = 0;
		crashAngle = 0;
		previousDirection = direction;
		currentDirection = direction;
		previousPosition = position;
		currentPosition = position;
		isSliding = true;
		Normalize(previousDirection);
		Normalize(currentDirection);
		adriftTime = 0;
		EnableActiveSound(true);
	}
	return true;
}
#pragma code_seg()
