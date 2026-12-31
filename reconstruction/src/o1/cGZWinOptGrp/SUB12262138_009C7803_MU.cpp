// flags: o1
// cGZWinOptGrp: paints the background and the outline.
#include "cGZWinOptGrp.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"

#pragma code_seg(".text$009C7803")
bool cGZWinOptGrp::GZPaint()
{
	if (backgroundImage)
	{
		member6C->BltTiled(backgroundImage, *backgroundImage->GetBufferArea(), rect24, 0, 0);
	}
	else if (optGrpFlags & kFlagFill)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (optGrpFlags & kFlagOutline)
	{
		cRZRect r;
		r.left = rect24.left;
		r.top = rect24.top;
		r.right = rect24.right - 1;
		r.bottom = rect24.bottom - 1;
		member6C->SetColor(outlineColorLeft);
		member6C->Line(r.left, r.top, r.left, r.bottom);
		member6C->SetColor(outlineColorTop);
		member6C->Line(r.left, r.top, r.right, r.top);
		member6C->SetColor(outlineColorRight);
		member6C->Line(r.right, r.top, r.right, r.bottom);
		member6C->SetColor(outlineColorBottom);
		member6C->Line(r.left, r.bottom, r.right, r.bottom);
	}
	return true;
}
#pragma code_seg()
