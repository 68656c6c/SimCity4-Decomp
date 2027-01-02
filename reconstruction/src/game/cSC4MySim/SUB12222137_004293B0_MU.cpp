#include "cISC43DRender.h"
#include "cSC4CameraControl.h"
#include "cSC4MySim.h"
#include "cSLString.h"

// The values of the render properties, 0x20 bytes each. +0x4BC is the value of property 0x25, DoAutoZoomAndRotationChanges.
struct RenderPropertyValues_004293B0 { char pad_0x00[0x4BC]; bool autoZoom; };

// known part of cSC4RenderProperties
struct RenderProperties_004293B0 { char pad_0x00[0x0C]; RenderPropertyValues_004293B0 *values; };

extern float gZero_004293B0;                              // 0x00B20E08
extern cISC43DRender *DAT_00b43dd0;
extern RenderProperties_004293B0 *gRenderProperties_004293B0;   // 0x00B43CC4

// nSC4UI::GenericNotificationDialog
void ShowNotificationDialog_004293B0(const cRZString &title, const cRZString &text);   // 0x0078DD80

// 0x00425890. Find calls it. The body is here because the compiler takes other registers in Find when it does not see it.
inline cSC4MySimDispatch::cLocation::cLocation(const cLocation &other)
	: mOccupant(other.mOccupant), mX(other.mX), mZ(other.mZ), mCellX(other.mCellX), mCellZ(other.mCellZ), mCityX(other.mCityX), mCityZ(other.mCityZ),
	  mInThisCity(other.mInThisCity), mIsCommute(other.mIsCommute), mWaitMinutes(other.mWaitMinutes), mField_0x24(other.mField_0x24)
{
}

#pragma code_seg(".text$004293B0")
// Moves the camera to the Sim: to its job, its residence or its place on the way. A dialog tells when the Sim works in a neighbour city.
void cSC4MySim::Find()
{
	cS3DVector3 position(gZero_004293B0, gZero_004293B0, gZero_004293B0);
	if (!DAT_00b43dd0)
		return;
	cSC4CameraControl *camera = DAT_00b43dd0->GetCameraControl();
	if (!camera)
		return;
	RenderProperties_004293B0 *properties = gRenderProperties_004293B0;

	cISC4BuildingOccupant *building;
	if (mState == 3)
	{
		building = mJob;
		if (building)
			goto haveBuilding;
		if (mJobCity)
		{
			cRZString name(*static_cast<const cIGZString *>(GetPersonalName()));
			cSLString titleFormat(0xea231e96, 0x2a7877e7, true);
			cSLString textFormat(0xea231e96, 0x0a7877f2, true);
			cRZString title;
			cRZString text;
			title.Sprintf(titleFormat.c_str(), name.c_str());
			text.Sprintf(textFormat.c_str(), name.c_str(), mJobCityName->c_str());
			ShowNotificationDialog_004293B0(title, text);
			goto done;
		}
	}
	else if (mState == 2 && (building = mResidence) != 0)
	{
	haveBuilding:
		building->AsOccupant()->GetPosition(&position);
	}
	else
	{
		cSC4MySimDispatch::cLocation location(mDispatch->GetCurrentLocation());
		if (location.mOccupant)
			location.mOccupant->GetPosition(&position);
	}

	if (properties && properties->values->autoZoom && camera->zoom < 3.0f)
		camera->SetZoom(4.0f);
	camera->SetViewTargetPosition(position);
done:
	mDispatch->mFollowCamera = true;
}
#pragma code_seg()
