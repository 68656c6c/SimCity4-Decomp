// cSC4View3DWin::GZOnMouseMove: passes the mouse move to the view input controls and scrolls the view at the window edges
#include <stdlib.h>
#pragma intrinsic(abs)
#include "cISC4City.h"
#include "cISC4TutorialSystem.h"
#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

extern cISC4City *gCity_007E9460;                                                             // 0x00B43CEC

struct tGameSettings_007E9460
{
	char pad_0x00[0xf09];
	bool edgeScrolling;                // +0xf09
};
extern tGameSettings_007E9460 *gGameSettings_007E9460;                                                 // 0x00B43CD8

class cEdgeScrollHost_007E9460                                                                // neutral name, the class is not known
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual bool vfn_0x30();
};
extern cEdgeScrollHost_007E9460 *gEdgeScrollHost_007E9460;                                                            // 0x00B43C9C

#pragma code_seg(".text$007E9460")
bool cSC4View3DWin::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	mouseModifiers = flags;
	bool allowScrolling = true;
	if (gCity_007E9460)
	{
		cISC4TutorialSystem *tutorial = gCity_007E9460->GetTutorialSystem();
		if (tutorial && tutorial->IsTutorial())
		{
			if (!tutorial->FilterLeftMouseClick(x, z, 0))
				return true;
			allowScrolling = tutorial->IsEdgeScrollingAllowed();
		}
	}
	if (abs(mouseDownX - x) > 3 || abs(mouseDownZ - z) > 3)
		mouseMoved = true;
	UpdateCursorTextPositions(x, z);

	for (int i = (int)persistentInputControls.size() - 1; i >= 0 && i < persistentInputControls.size(); --i)
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(persistentInputControls[i]);
		control->OnMouseMove(x, z, flags);
	}
	for (int i = (int)inputControls.size() - 1; i >= 0 && i < inputControls.size(); --i)
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(inputControls[i]);
		if (control->OnMouseMove(x, z, flags))
			break;
	}

	cISC4ViewInputControl *current = GetCurrentViewInputControl();
	if (allowScrolling && gGameSettings_007E9460->edgeScrolling)
	{
		if ((!current || !current->IsSelfScrollingView()) && (gEdgeScrollHost_007E9460->vfn_0x30() || (current && current->AmCapturing())))
		{
			if (x <= 1)
				edgeScrollX = -1;
			else
				edgeScrollX = x >= GetW() - 1 ? 1 : 0;
			if (z <= 1)
				edgeScrollZ = -1;
			else
				edgeScrollZ = z >= GetH() - 1 ? 1 : 0;
			RecalcScrollVelocity();
		}
		else if (!gEdgeScrollHost_007E9460->vfn_0x30() && (edgeScrollX != 0 || edgeScrollZ != 0))
		{
			edgeScrollX = 0;
			edgeScrollZ = 0;
			RecalcScrollVelocity();
		}
	}
	else
	{
		edgeScrollX = 0;
		edgeScrollZ = 0;
		RecalcScrollVelocity();
	}
	return true;
}
#pragma code_seg()
