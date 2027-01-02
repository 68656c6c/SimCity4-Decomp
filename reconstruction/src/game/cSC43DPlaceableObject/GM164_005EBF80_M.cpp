#include <vector>
#include "cISTEOverlayManager.h"

// The order of the slots is that of the class table 0x00AA4468; names of the fields are ours. Only what the function uses.
class cSC43DPlaceableObject
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual bool IsVisible();                     // +0x28, 0x005EBC50, our name
	void DoOverlayVisibilityChange();

	char pad_0x04[0x10 - 0x04];
	std::vector<uint32_t> overlays;               // +0x10, ids
	cISTEOverlayManager *overlayManager;          // +0x1c
	char pad_0x20[0x2c - 0x20];
	uint8_t flags;                                // +0x2c, the low byte of a dword, 1: overlays visible
};
#pragma code_seg(".text$005EBF80")
void cSC43DPlaceableObject::DoOverlayVisibilityChange()
{
	bool visible;
	if (IsVisible() && (flags & 1))
		visible = true;
	else
		visible = false;
	if (!overlays.empty())
	{
		for (uint32_t i = 0; i < overlays.size(); i++)
			overlayManager->SetOverlayEnabled(overlays[i], visible);
	}
}
#pragma code_seg()
