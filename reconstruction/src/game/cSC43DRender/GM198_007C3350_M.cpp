#include "cIGZGDriver.h"
#include "cSC43DRender.h"
#include "SC4DrawContext.h"

extern cIGZGDriver *DAT_00b4e1ec;

#pragma code_seg(".text$007C3350")
void cSC43DRender::ClearViewportWithSolidColor(const float *color, bool clearDepth, bool)
{
	DAT_00b4e1ec->ClearColor(color[0], color[1], color[2], color[3]);
	drawContext->EnableColorMaskFlag(true);
	if (clearDepth)
	{
		drawContext->EnableDepthMaskFlag(true);
		DAT_00b4e1ec->ClearDepth(this->clearDepth);
		DAT_00b4e1ec->Clear(0x5000);
	}
	else
	{
		DAT_00b4e1ec->Clear(0x4000);
	}
	DAT_00b4e1ec->ClearColor(clearColor.red, clearColor.green, clearColor.blue, clearColor.alpha);
}
#pragma code_seg()
