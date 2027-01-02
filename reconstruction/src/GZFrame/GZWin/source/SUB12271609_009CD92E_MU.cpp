// flags: o1
// The message box; class and members in cGZWinMsgBox.h.
#include "gzcom.h"
#include "cGZWinMsgBox.h"
#include "cIGZDrawContext.h"

void RZDrawBevel(cIGZDrawContext *draw, const cRZRect *rect, uint32_t colorA, uint32_t colorB);   // 0x008D9470

#pragma code_seg(".text$009CD92E")
bool cGZWinMsgBox::GZPaint()
{
	if (image)
		member6C->BltTiled(image, *image->GetBufferArea(), rect24, 0, 0);
	else
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	RZDrawBevel(member6C, &rect24, frameA, frameB);
	return true;
}
#pragma code_seg()
