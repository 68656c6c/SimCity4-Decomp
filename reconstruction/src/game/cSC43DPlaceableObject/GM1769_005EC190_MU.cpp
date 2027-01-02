#include <vector>
#include "cISTEOverlayManager.h"
#include "cISTETerrainView.h"

namespace SL { cISTETerrainView *TerrainView(); }   // 0x00602160

// The order of the slots is that of the class table 0x00AA4468; names of the fields are ours. Only what the function uses.
class cSC43DPlaceableObject
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c();                      // AddOverlay()
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual bool IsVisible();                     // +0x28, 0x005EBC50, our name
	bool AddOverlay(uint32_t id);

	char pad_0x04[0x10 - 0x04];
	std::vector<uint32_t> overlays;               // +0x10, ids
	cISTEOverlayManager *overlayManager;          // +0x1c
	char pad_0x20[0x2c - 0x20];
	uint8_t flags;                                // +0x2c, the low byte of a dword, 1: overlays visible
};
#pragma code_seg(".text$005EC190")
bool cSC43DPlaceableObject::AddOverlay(uint32_t id)
{
	overlays.push_back(id);
	if (!overlayManager)
	{
		cISTEOverlayManager *manager = SL::TerrainView()->GetOverlayManager(0);
		cISTEOverlayManager *old = overlayManager;
		if (manager != old)
		{
			if (manager)
				manager->AddRef();
			overlayManager = manager;
			if (old)
				old->Release();
		}
	}
	overlayManager->SetOverlayEnabled(id, (flags & 1) && IsVisible());
	return true;
}
#pragma code_seg()
