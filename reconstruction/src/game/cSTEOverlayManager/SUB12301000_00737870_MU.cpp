#include "cIGZGDriver.h"
#include "cISC43DRender.h"
#include "cISC4LightingManager.h"
#include "cSTEOverlayManager.h"

extern cISC43DRender *DAT_00b43dd0;

#pragma code_seg(".text$00737870")
// With the mask texture only.
void cSTEOverlayManager::DrawShadowsRough(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<uint32_t> &ids)
{
	if (ids.empty())
		return;
	context->SetRenderState(drawStates[4]);
	bool wasEnabled = context->driver->IsEnabled(7);
	context->driver->Enable(7);
	cS3DVector4 color;
	float &strength = color.w;
	float referenceFactor;
	DAT_00b43dd0->GetLightingManager()->GetShadowParams(strength, referenceFactor, reinterpret_cast<cS3DVector3 &>(color));   // 0x007D6B70 writes three floats
	context->SetTexColor(color);
	if (referenceFactor > 0.0)
	{
		context->EnableAlphaTestFlag(true);
		context->SetAlphaFunc(6, strength * referenceFactor);
	}
	else
	{
		context->EnableAlphaTestFlag(false);
	}
	context->SetTexture(*maskTexture.p->textureId, 0);
	context->SetTexFiltering(1, 1, 0);
	context->SetTexWrapModes(2, 2, 0);
	context->SetTexCombiner(reinterpret_cast<const cGDCombiner &>(combiner0), 0);
	context->SetDepthOffset(3);
	drawnShadowCount = 0;
	for (uint32_t i = 0; i < ids.size(); ++i)
	{
		int index = ids[i];
		if (overlays.slots[index].next == -1)
		{
			const cOverlay &overlay = overlays.slots[index];
			if ((overlay.flags & (kShadow | kEnabled)) == (kShadow | kEnabled))
			{
				context->SetTexTransform4(viewTransform * overlay.maskTransform, 0);
				DrawRect(context, overlay.cells);
				++drawnShadowCount;
			}
		}
	}
	if (!wasEnabled)
		context->driver->Disable(7);
}
#pragma code_seg()
