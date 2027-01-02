#include "cSC4EffectsManager.h"
#include "cIGZMessage2Standard.h"
#include "cIGZString.h"
#include "cISC4App.h"
#include "cISC4OccupantManager.h"
#include "cRZCmdLine.h"
#include "SC4ViewUtilities.h"
#include "SC4MessageIDs.h"

extern cISC4EffectsManager *g_b43d1c_00594120;
inline cISC4EffectsManager *EffectsManager() { return g_b43d1c_00594120; }   // as in 0x005AEF20
extern cISC4App *g_b43c94_00594120;
extern cISC4OccupantManager *g_b43d0c_00594120;
extern SC4ViewUtilities *g_b43dd8_00594120;
class cISC4Occupant_00594120;
bool RemoveOccupantCallback_00594120(cISC4Occupant_00594120 *occupant, void *context);   // 0x0058F140. It calls DoOccupantInserted(), so the name of this callback, which comes from symbols.txt, is wrong

struct cViewState_00594120 { int zoom, rotation; };            // sent before and after the view changes, the type name is a guess

#pragma code_seg(".text$00594120")
bool cSC4EffectsManager::DoMessage(cIGZMessage2 *baseMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(baseMessage);
	uint32_t type = message->GetType();
	if (!triggersByMessage.empty())
	{
		std::hash_map<uint32_t, int>::iterator it = triggersByMessage.find(type);
		if (it != triggersByMessage.end())
		{
			cRZAutoRefCount<cISC4VisualEffect> effect;
			if (EffectsManager()->CreateVisualEffect(messageTriggers[it->second].effectName.c_str(), reinterpret_cast<cISC4VisualEffect **>(effect.AsPPVoid())))
			{
				cS3DVector3 position = SurfacePointTo3D(cityCenter);
				cS3DTransform transform;
				transform.SetPosition(cS3DVector3(position.x, position.y + 4.0f, position.z));
				effect->SetSourceTransform(transform);
				effect->Start(0);
			}
		}
	}
	switch (type)
	{
	case kSC4MessagePreCityShutdown:
		cityClosing = true;
		return true;
	case kSC4MessagePostCityInit:
	{
		// The listing takes this into its own register (0x005942B7) before the timer address and passes that copy to both calls.
		// A pointer of its own for this, passed to StartPeriodic, as in 0x0050E4D0, 0x0050E620 and 0x0050E8B0 (0x0050E4D0 and 0x0050E620 also differ without it).
		cISC4EffectsManager *manager = this;
		effectsTimer.StartPeriodic(1000, manager);
		g_b43d0c_00594120->IterateOccupants(reinterpret_cast<bool (*)(cISC4Occupant *, void *)>(RemoveOccupantCallback_00594120), manager, 0, 0, (uint32_t)0);
		return true;
	}
	case 0x230e27ac:
		if (g_b43c94_00594120->GetDebugFunctionalityEnabled())
		{
			cRZCmdLine arguments(static_cast<cIGZString *>(message->GetVoid2())->ToChar());
			switch (message->GetData1())
			{
			case 0x4921ff8e:
				arguments.EraseArgument(0);
				return DoEffectCheat(arguments);
			case 0x4921ff8f:
				field_0xddc = !field_0xddc;   // the cheat "HeapCheck"
				break;
			case 0x4921ff8d:
				arguments.EraseArgument(0);
				return DoSnowCheat(arguments);
			}
			return true;
		}
		break;
	case 0x2acd2cf3:
	{
		int x = message->GetData1();
		int y = message->GetData2();
		cS3DVector3 ray[2];
		g_b43dd8_00594120->ViewportPositionToRay(x, y, &ray[0].x, &ray[1].x);
		for (uint32_t i = 0; i < activeVisualEffects.size(); ++i)
		{
			uint32_t index = activeVisualEffects[i];
			if (visualEffects[index]->IsStarted())
				visualEffects[index]->SetVectorParams(14, ray, 2);
		}
		return true;
	}
	case 0x697d01ed:
		DoEffectsTick();
		return true;
	case kSC4MessageSimNewDay:
		UpdateSnowline();
		return true;
	case kSC4MessageAnimationTick:
		DoAnimationTick(message->GetData2());
		return true;
	case kSC4MessageViewZRChange3:
	case kSC4MessagePostViewInit:
	{
		cViewState_00594120 *previous = static_cast<cViewState_00594120 *>(message->GetVoid1());
		cViewState_00594120 *current = static_cast<cViewState_00594120 *>(message->GetVoid2());
		if (type == kSC4MessagePostViewInit || previous->zoom != current->zoom)
			DoZoomChanged(current->zoom);
		if (previous->rotation != current->rotation)
			DoRotationChanged();
		return true;
	}
	case kSC4MessageRemoveOccupant:
		DoOccupantRemoved(static_cast<cISC4Occupant *>(message->GetVoid1()));
		return true;
	case kSC4MessageInsertOccupant:
		DoOccupantInserted(static_cast<cISC4Occupant *>(message->GetVoid1()));
		return true;
	case 0xc9f775bb:
		DoRenderPropertiesChanged();
		return true;
	case kSC4MessagePostAppServicesInitComplete:
		cityRunning = true;
		UpdateActiveVisualEffects();
		break;
	}
	return true;
}
#pragma code_seg()
