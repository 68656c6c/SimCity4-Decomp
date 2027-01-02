#include <vector>
#include "cIS3DModelInstance.h"
#include "cISTEOverlayManager.h"

void __cdecl FreeMemory(void *block);   // 0x005E5620, our name

// The order of the slots is that of the class table 0x00AA4468; names of the fields are ours. Only what the function uses.
class cSC43DPlaceableObject
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void RemoveAll();                     // +0x2c
	virtual void vfn_0x30();
	virtual void SetZoomLevelsCreatedFor(uint32_t zoomLevels);
	virtual void vfn_0x38();
	virtual void SetRotationsCreatedFor(uint32_t rotations);
	void RemoveModelsFromRenderer();              // 0x005EC050

	int16_t field_0x04;
	int16_t modelCount;                           // +0x06
	cIS3DModelInstance *firstModel;               // +0x08
	cIS3DModelInstance **moreModels;              // +0x0c, modelCount - 1 of them
	std::vector<uint32_t> overlays;               // +0x10, ids
	cISTEOverlayManager *overlayManager;          // +0x1c
	char pad_0x20[0x2c - 0x20];
	uint8_t flags;                                // +0x2c, the low byte of a dword, 2: visible, its models are then in the renderer
};
#pragma code_seg(".text$005EC240")
void cSC43DPlaceableObject::RemoveAll()
{
	if (flags & 2)
		RemoveModelsFromRenderer();
	if (modelCount != 0)
	{
		firstModel->SetOwner(0);
		firstModel->Release();
		firstModel = 0;
		int i = 0;
		int count = modelCount - 1;
		for (; i < count; i++)
		{
			moreModels[i]->SetOwner(0);
			moreModels[i]->Release();
		}
		FreeMemory(moreModels);
		moreModels = 0;
		modelCount = 0;
	}
	if (!overlays.empty())
	{
		for (uint32_t i = 0; i < overlays.size(); i++)
			overlayManager->RemoveOverlay(overlays[i]);
		overlays.clear();
	}
	SetZoomLevelsCreatedFor(0);
	SetRotationsCreatedFor(0);
}
#pragma code_seg()
