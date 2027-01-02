#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00739490")
bool cSTEOverlayManager::Update(SC4DrawContext *context)
{
	DrawOverlays(context);
	return true;
}
#pragma code_seg()
