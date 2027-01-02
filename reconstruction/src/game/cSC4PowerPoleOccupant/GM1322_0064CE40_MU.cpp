#include "SC4ViewUtilities.h"
#include "cSC4PowerPoleOccupant.h"

extern SC4ViewUtilities *DAT_00B43DD8;
extern bool DAT_00b46764_0064CC20;   // sbInited in the Mac builds

#pragma code_seg(".text$0064CE40")
bool cSC4PowerPoleOccupant::Init(cISCResExemplar *resExemplar, int32_t newDirections)
{
	if (!DAT_00b46764_0064CC20)
		StaticInit();
	if (!IsInitialized())
	{
		Init();
		rotation = DAT_00B43DD8->rotation;
		zoom = DAT_00B43DD8->zoom;
		directions = newDirections;
		SetResExemplar(resExemplar);
		LoadModel();
		InitConnectionPoints();
		floorVertices.clear();
		walls[0].clear();
		walls[1].clear();
		drawAttributes.flags = 0;
		drawAttributes.highlight = 0;
		drawAttributes.opacity = 1.0f;
		if (distressed)
			SetDistressed(true);
	}
	return true;
}
#pragma code_seg()
