#include "SC4ViewUtilities.h"
#include "cRZRect.h"
#include "cSC4MySim.h"

extern SC4ViewUtilities *DAT_00b43dd8;

#pragma code_seg(".text$00425030")
// the place of a building on the screen: the middle of its box, a little above it
static void GetScreenPosition(cISC4BuildingOccupant *building, int32_t *x, int32_t *y)
{
	SC4ViewUtilities *viewUtilities = DAT_00b43dd8;
	cS3DVector3 low, high;
	building->AsOccupant()->GetBoundingBox(&low, &high);
	viewUtilities->ProjectPointToViewportCoordinates2D(&low.x);
	viewUtilities->ProjectPointToViewportCoordinates2D(&high.x);
	*x = (int32_t)((low.x + high.x) * 0.5f);
	if (low.y < high.y)
		*y = (int32_t)(low.y - 5.0f);
	else
		*y = (int32_t)(high.y - 5.0f);
}
#pragma code_seg()

#pragma code_seg(".text$00425EA0")
void cSC4MySim::UpdateResidence()
{
	if (mState && mResidence && mResidenceBox)
	{
		int32_t screen[3];   // x, unused, y. The point is then written over the first two: this gives the order of instructions of the program.
		GetScreenPosition(mResidence, &screen[0], &screen[2]);
		cISC4WinCalloutBox *box = mResidenceBox;
		cRZPoint place;
		place.y = screen[2];
		place.x = screen[0];
		cRZPoint &point = *(cRZPoint *)screen;
		point = place;
		box->SetPointOfInterest(point);
	}
}
#pragma code_seg()
