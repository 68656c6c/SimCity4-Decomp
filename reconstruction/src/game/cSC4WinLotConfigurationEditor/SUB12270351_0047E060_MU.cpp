#include <vector>
#include "cIGZBuffer.h"
#include "cIGZWinBMP.h"
#include "cRZRect.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

enum { kDrawFills = 0x8001, kDrawLines = 0x8004 };

inline void LotToScreen(const cSC4WinLotConfigurationEditor &editor, float x, float z, int32_t &screenX, int32_t &screenY)
{
	screenX = (int32_t)(x / editor.unitsPerPixel);
	screenY = (int32_t)(z / editor.unitsPerPixel);
}

#pragma code_seg(".text$0047E060")
void cSC4WinLotConfigurationEditor::DrawCurrentLotConfiguration()
{
	cIGZBuffer *context = 0;
	if (lotImage->GetBMP(0x20732180, (void **)&context))
	{
		uint32_t background = MakeFillColor(0xc0, 0xc0, 0xc0);
		if (context->Lock(kDrawFills))
		{
			context->Fill(background, 0);
			context->Unlock(kDrawFills);
		}
		if (context->Lock(kDrawLines))
		{
			uint32_t gridColor = MakeFillColor(0x80, 0x80, 0x80);
			{
				int first, last;
				LotToScreen(*this, 0.0f, (float)(lotConfiguration->depth << 4), first, last);
				for (int column = 0; column <= lotConfiguration->width; ++column)
				{
					int x = (int)((float)(column * 16) / unitsPerPixel);
					context->DrawLine(x, first, x, last, gridColor, 1);
				}
			}
			{
				int first, last;
				LotToScreen(*this, 0.0f, (float)(lotConfiguration->width << 4), first, last);
				for (int row = 0; row <= lotConfiguration->depth; ++row)
				{
					int y = (int)((float)(row * 16) / unitsPerPixel);
					context->DrawLine(first, y, last, y, gridColor, 1);
				}
			}
			context->Unlock(kDrawLines);
		}
		{
			uint32_t black = MakeFillColor(0, 0, 0);
			cRZRect area;
			GetLotScreenArea(area);
			int bottom = area.bottom + 6;
			int right = area.right + 6;
			if (context->Lock(kDrawLines))
			{
				int innerTop = area.top + 6;
				context->DrawLine(area.right, area.top, right, area.top + 6, black, 1);
				context->DrawLine(right, innerTop, right, bottom, black, 1);
				context->DrawLine(area.right, bottom - 6, right, bottom, black, 1);
				int innerLeft = area.left + 6;
				context->DrawLine(area.left, area.bottom, area.left + 6, bottom, black, 1);
				context->DrawLine(innerLeft, bottom, right, bottom, black, 1);
				context->DrawLine(right - 6, area.bottom, right, bottom, black, 1);
				context->Unlock(kDrawLines);
			}
		}
		for (std::vector<cSC4LotConfigurationObject>::reverse_iterator it = lotConfiguration->objects.rbegin(); it != lotConfiguration->objects.rend(); ++it)
			DrawLotConfigurationObject(*it, context);
		if (!lotConfiguration->fenceSegments.empty())
		{
			uint32_t red = MakeFillColor(0xdc, 0, 0);
			if (context->Lock(kDrawLines))
			{
				int count = lotConfiguration->fenceSegments.size();
				for (int i = 0; i < count; ++i)
				{
					const SC4Rect<int8_t> &edge = lotConfiguration->fenceSegments[i];
					SC4Rect<float> line((float)(edge.left << 4), (float)(edge.top << 4), (float)(edge.right << 4), (float)(edge.bottom << 4));
					cRZRect screen;
					LotToScreen(*this, line.left, line.top, screen.left, screen.top);
					LotToScreen(*this, line.right, line.bottom, screen.right, screen.bottom);
					context->DrawLine(screen.left, screen.top, screen.right, screen.bottom, red, 1);
				}
			}
			context->Unlock(kDrawLines);
		}
		{
			cRZRect area;
			GetLotScreenArea(area);
			lotImage->SetImageArea(cRZRect(0, 0, area.right + 7, area.bottom + 7));
		}
		lotImage->AsIGZWin()->InvalidateSelfAndParents();
	}
	context->Release();
}
#pragma code_seg()
