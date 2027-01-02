#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4ModelMaker.h"
#include "SC4ViewUtilities.h"
#include <list>
#include <new>
#include "cGZAllocatorServiceSTLAllocator.h"

// Declared here: one more function in SC4ViewUtilities.h changes the code of 0x00753E00.
class SC4ViewUtilities_00495B00 : public SC4ViewUtilities
{
public:
	void GetCameraViewAnglesForRotation(int32_t rotation, int32_t zoom, float &yaw, float &pitch, float &projectedPitch);   // 0x007F7780
};

// The destructor is a call to 0x00413FE0 in the binary.
class cOccupantList_00495B00 : public std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> >
{
public:
	~cOccupantList_00495B00();
};

// Flushes the input queue at the end of its scope if at least interval ms have passed.
class cSC4AutoFlushInputMessageQueue
{
public:
	cSC4AutoFlushInputMessageQueue(uint32_t newInterval);   // 0x005F8630
	~cSC4AutoFlushInputMessageQueue();                      // 0x005F90D0

private:
	uint32_t interval;
	uint32_t state[7];
};

// Shows another cursor while it lives.
class cRZAutoCursor
{
public:
	cRZAutoCursor(int cursor);   // 0x00891D9A
	~cRZAutoCursor();            // 0x00891DCA

private:
	bool isSet;
};

void FillTextures_0048EEA0(cRZAutoRefCount<cS3DTextureBinding> *first, cRZAutoRefCount<cS3DTextureBinding> *last, cS3DTextureBinding *const *texture);   // 0x0048EEA0
void SC4FlushInputMessageQueue_00495B00();   // 0x005F8610

// Loads the models of the occupants again for a new zoom and rotation, in the background or at once.
#pragma code_seg(".text$00495B00")
void cSC4ModelMaker::DoZoomAndRotationChange(int32_t fromZoom, int32_t fromRotation, int32_t toZoom, int32_t toRotation)
{
	cSC4AutoFlushInputMessageQueue flushAll(1000);
	bool changed = true;
	if (fromZoom != toZoom)
	{
		cS3DTextureBinding *noTexture = 0;
		FillTextures_0048EEA0(effectTextures, effectTextures + 5, &noTexture);
	}
	else if (fromRotation == toRotation)
	{
		changed = false;
	}
	if (changed)
	{
		canUnloadModels = true;
		if (occupantManager)
		{
			cRZAutoCursor cursor(0xf);
			cSC4AutoFlushInputMessageQueue flush(1000);
			oldZoom = fromZoom;
			oldRotation = fromRotation;
			newZoom = toZoom;
			newRotation = toRotation;
			static_cast<SC4ViewUtilities_00495B00 *>(viewUtilities)->GetCameraViewAnglesForRotation(toRotation, toZoom, yaw, pitch, projectedPitch);
			viewAngle = viewUtilities->rotationAngle;
			// The decision is saved and used again after RemoveModelsInappropriateForRotation. The binary has no second branch, but its
			// block order shows it: the shared end (0x00495C2B) follows the background arm, and the arm that lists the occupants
			// (0x00495C55) stands behind the return and jumps back. With one decision and two arms cl gives another order.
			// The contributor reports a second test after that call in the Mac edition as well.
			const bool loadInBackground = usesBackgroundLoader && !saving;
			if (loadInBackground && fromRotation != toRotation)
				RemoveModelsInappropriateForRotation(toRotation);
			if (!loadInBackground)
			{
				if (usesBackgroundLoader)
				{
					backgroundLoader->CancelAllLoadTasks();
					backgroundLoadActive = false;
				}
				cOccupantList_00495B00 changedOccupants;
				zoomRotationFilter->SetZoomAndRotation(newZoom, newRotation);
				occupantManager->GetOccupantsByOccupantManagerCells(reinterpret_cast<std::list<cISC4Occupant *> &>(changedOccupants), 0, 0, zoomRotationFilter, -1);
				if (!changedOccupants.empty())
				{
					changesManyModels = true;
					for (cOccupantList_00495B00::iterator it = changedOccupants.begin(), last = changedOccupants.end(); it != last; ++it)
					{
						cISC4Occupant *occupant = *it;
						LoadOccupantModelsForZoomAndRotation(occupant, newZoom, newRotation);
						occupant->Release();
					}
					changesManyModels = false;
					SC4Rect<int32_t> cells(0, 0, cityWidth - 1, cityDepth - 1);
					DoTerrainHidingForCells(cells, false);
					terrain->RedisplayTerrain(false, false, cityCells, 0);
				}
			}
			else
			{
				backgroundLoadActive = true;
				backgroundLoader->StartLoadingForZoomAndRotation(newZoom, newRotation, modelLoadRect, viewCenter);
				lastLoadCenter = viewCenter;
			}
			SC4FlushInputMessageQueue_00495B00();
		}
	}
}
#pragma code_seg()
