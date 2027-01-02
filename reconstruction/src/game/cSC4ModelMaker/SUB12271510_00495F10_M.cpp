#include "cIGZMessage2Standard.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4ModelMaker.h"
#include "SC4MessageIDs.h"

class cIGZProperties   // another view of cSC4RenderProperties; the name of the method is a guess
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual int32_t GetInt(int32_t index);   // +0x1c
};

// cRZAutoRefCount<cISC4Occupant> with a call of AsPPVoid (0x004F20A0); cSC4ModelMaker.h needs that function expanded for the same type.
struct cOccupantReference_00495F10
{
	cISC4Occupant *occupant;

	void **AsPPVoid();
};

extern cISC4City *gCity;
extern cISC4LotManager *gLotManager;
extern cIGZProperties *gRenderProperties;
extern SC4ViewUtilities *DAT_00b43dd8;
extern int32_t DAT_00b216fc;   // nModelLODOffset

#pragma code_seg(".text$00495F10")
bool cSC4ModelMaker::DoMessage(cIGZMessage2 *pMessage)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(pMessage);
	switch (message->GetType())
	{
	case kSC4MessagePreSave:
		saving = true;
		break;
	case kSC4MessageBuildingVisualStateChange:
	{
		cOccupantReference_00495F10 building;
		building.occupant = 0;
		cIGZUnknown *source = message->GetIGZUnknown();
		if (source != 0 && source->QueryInterface(0x26bb767e, building.AsPPVoid()))
		{
			cS3DVector3 position;
			int32_t cellZ, cellX;
			building.occupant->GetPosition(&position);
			gCity->PositionToCell(position.x, position.z, cellX, cellZ);
			cISC4Lot *lot = gLotManager->GetLot(cellX, cellZ, false);
			uint32_t condition = 0;
			if (lot != 0)
				condition = lot->GetCondition();
			building.occupant->GetOrCreatePlaceableObject();
			cISC4Occupant *occupant = building.occupant;
			ApplyLotStateEffect(occupant, occupant->GetType(), condition, condition);
		}
		if (building.occupant != 0)
			building.occupant->Release();
		break;
	}
	case kSC4MessagePostViewFilterChange:
	{
		cSC4ViewFilterInformation *oldFilter = static_cast<cSC4ViewFilterInformation *>(message->GetVoid1());
		DoViewFilterChange(oldFilter, static_cast<cSC4ViewFilterInformation *>(message->GetVoid2()));
		break;
	}
	case kSC4MessagePostSave:
		saving = false;
		break;
	case kSC4MessageBuildingCompletionChange:
		DoBuildingCompletionChanged(static_cast<cISC4BuildingOccupant *>(message->GetVoid1()));
		break;
	case kSC4MessagePostCityInit:
		DoPostCityInit();
		break;
	case kSC4MessageDeferOccupantOperations:
	{
		bool enable = message->GetData1() != 0;
		EnableDeferredOccupantOperations(enable);
		break;
	}
	case kSC4MessageDestroyOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantDestroyed(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageCreateOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (occupant->IsInitialized())
			DoOccupantCreated(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageAnimationTick:
		message->GetData2();
		if (backgroundLoader != 0)
			backgroundLoader->ProcessBackgroundThreadToMainThreadCommunications();
		break;
	case kSC4MessageInsertOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantInserted(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageShowOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantShown(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantRemoved(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageChangeOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantChanged(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageViewZRChange3:
	case kSC4MessagePostViewInit:
		if (!viewChangePending && DAT_00b43dd8 != 0)
		{
			const int32_t *view = static_cast<const int32_t *>(message->GetVoid2());   // zoom and rotation
			zoom = newZoom = view[0];
			rotation = newRotation = view[1];
		}
		break;
	case kSC4MessageViewZRChange2:
	{
		const int32_t *oldView = static_cast<const int32_t *>(message->GetVoid1());
		const int32_t *newView = static_cast<const int32_t *>(message->GetVoid2());
		if (viewChangePending)
		{
			pendingZoom = newView[0];
			pendingRotation = newView[1];
			break;
		}
		UpdateModelLoadRect();
		DoZoomAndRotationChange(oldView[0], oldView[1], newView[0], newView[1]);
		break;
	}
	case kSC4MessageMoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantMoved(occupant, message->GetData2() != 0, message->GetData3());
		break;
	}
	case kSC4MessageViewTChange2:
		UpdateModelLoadRect();
		DoViewTranslationChange();
		break;
	case 0xba44eb51:
		UnloadUnnecessaryModels();
		break;
	case 0xc9da96ea:
		DoLightingChanged();
		break;
	case kSC4MessageOccupantHighlightChange:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		DoOccupantHilighted(occupant, message->GetData2(), message->GetData3());
		break;
	}
	case kSC4MessageMouseScrollBegin:
		mouseScrolling = true;
		if (usesBackgroundLoader && backgroundLoader != 0)
			backgroundLoader->SuspendLoading();
		break;
	case 0xc9f775bb:
	{
		int32_t offset = gRenderProperties->GetInt(0x16);
		if (offset < 0)
			offset = 0;
		else if (offset > 2)
			offset = 2;
		DAT_00b216fc = offset;
		break;
	}
	case 0xe99b3d4d:
	{
		cIGZUnknown *source = message->GetIGZUnknown();
		cISC4Lot *lot = 0;
		if (source != 0 && source->QueryInterface(0xe818fced, reinterpret_cast<void **>(&lot)))
		{
			uint32_t oldState = message->GetData1();
			uint32_t newState = message->GetData2();
			message->GetData3();
			DoLotStateChanged(lot, oldState, newState);
			lot->Release();
		}
		break;
	}
	case kSC4MessageMouseScrollEnd:
		mouseScrolling = false;
		UpdateModelLoadRect();
		if (usesBackgroundLoader && backgroundLoader != 0)
			backgroundLoader->ResumeLoading();
		DoViewTranslationChange();
		break;
	case kSC4MessagePropStateChange:
	{
		cISC4PropOccupant *prop = static_cast<cISC4PropOccupant *>(message->GetVoid1());
		uint8_t state = static_cast<uint8_t>(message->GetData2());
		DoPropStateChanged(prop, state);
		break;
	}
	}
	return true;
}
#pragma code_seg()
