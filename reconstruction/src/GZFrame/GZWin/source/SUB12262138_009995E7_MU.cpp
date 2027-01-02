// flags: o1
// cGZWinGen::GZPaint: lets the window procedure paint the window (0xA2BF8ACD); otherwise draws the background image or
// the fill colour and the bevel. Then tells it before (0xA2BF8ACE) and after (0xA2BF8ACF) its overlay.
#include "cGZMessage.h"
#include "cGZWinGen.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"
#include "cIGZWinProc.h"

void RZDrawBltEdge(cIGZDrawContext *draw, cIGZBuffer *image, const cRZRect &cell, const cRZRect &area, bool fillCenter);   // 0x008D8800
void RZDraw3DRectangleOutline(cIGZDrawContext *draw, const cRZRect &area, uint32_t light, uint32_t dark);   // 0x008D9470
void RZDrawRaisedRect(cIGZDrawContext *draw, const cRZRect *area, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009995E7")
bool cGZWinGen::GZPaint()
{
	if (genFlags & 0x8000)
		return true;
	bool painted = false;
	if (winProc)
	{
		cGZMessage message;
		message.type = 0xa2bf8acd;
		message.data2 = 0;
		message.data3 = 0;
		message.data1 = reinterpret_cast<uint32_t>(&rect24);
		painted = winProc->DoWinProcMessage(this, message)
			|| (winProc && winProc->DoWinMsg(this, message.type, message.data1, message.data2, 0));
	}
	if (!painted)
	{
		if (background)
		{
			if (!(genFlags & 0x2000))
			{
				if (backgroundBlitType == 0)
					member6C->BltTiled(background, *background->GetBufferArea(), rect24, 0, 0);
				else if (backgroundBlitType == 1)
					member6C->Blt(background, *background->GetBufferArea(), rect24);
				else if (backgroundBlitType == 2)
				{
					cRZRect cell(0, 0, static_cast<uint32_t>(background->Width()) / 3, static_cast<uint32_t>(background->Height()) / 3);
					RZDrawBltEdge(member6C, background, cell, rect24, true);
				}
			}
			if (!(genFlags & 0x4000))
				RZDraw3DRectangleOutline(member6C, rect24, 0xffffffff, 0xff000000);
		}
		else if (genFlags & 0x4000)
		{
			if (!(genFlags & 0x2000))
			{
				member6C->SetColor(GetFillColorRGB());
				member6C->Fill(rect24);
			}
		}
		else if (genFlags & 0x2000)
			RZDraw3DRectangleOutline(member6C, rect24, 0xffffffff, 0xff000000);
		else
			RZDrawRaisedRect(member6C, &rect24, GetFillColorRGB(), true, 1);
	}
	if (winProc)
	{
		cGZMessage message;
		message.type = 0xa2bf8ace;
		message.data2 = 0;
		message.data3 = 0;
		message.data1 = reinterpret_cast<uint32_t>(&rect24);
		if (!winProc->DoWinProcMessage(this, message) && winProc)
			winProc->DoWinMsg(this, message.type, message.data1, message.data2, message.data3);
		message.type = 0xa2bf8acf;
		if (!winProc->DoWinProcMessage(this, message) && winProc)
			winProc->DoWinMsg(this, message.type, message.data1, message.data2, message.data3);
	}
	return true;
}
#pragma code_seg()
