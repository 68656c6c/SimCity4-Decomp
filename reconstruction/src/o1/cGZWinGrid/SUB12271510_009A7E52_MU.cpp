// flags: o1
#include "cGZWinGrid.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"
#include "cIGZFont.h"

// 0x0048ED90, visible body (integrated: GM168_0048ED90_M.cpp)
inline bool cRZRect::Intersect(const cRZRect &a, const cRZRect &b)
{
	if (a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom)
	{
		bottom = 0;
		top = 0;
		right = 0;
		left = 0;
		return false;
	}
	left = a.left > b.left ? a.left : b.left;
	top = a.top > b.top ? a.top : b.top;
	right = a.right < b.right ? a.right : b.right;
	bottom = a.bottom < b.bottom ? a.bottom : b.bottom;
	return true;
}

enum { kNoColor = 0x40000000 };

#pragma code_seg()
#pragma code_seg()

#pragma code_seg(".text$009A7E52")
// Fills the background of a cell and draws its item: an image (type 4) or a text (type 2).
void cGZWinGrid::DrawCell(OwnerDrawInfo &info)
{
	cRZRect rect = *info.rect;
	if ((flags & 0x20) && gridColorA != kNoColor)
		rect.left += gridLineWidthA;
	if ((flags & 0x40) && gridColorB != kNoColor)
		rect.top += gridLineWidthB;
	cRZRect clip = rect;
	if (info.clip)
		clip.Intersect(clip, *info.clip);
	if (!(flags & 0x20000))
	{
		if (info.selected)
		{
			if (info.format->colors[5] != kNoColor && info.buffer->Lock(0x8001))
			{
				info.buffer->Fill(info.format->colors[5], clip, 0);
				info.buffer->Unlock(0x8001);
			}
		}
		else
		{
			if (info.format->colors[1] != kNoColor && info.buffer->Lock(0x8001))
			{
				info.buffer->Fill(info.format->colors[1], clip, 0);
				info.buffer->Unlock(0x8001);
			}
		}
	}
	rect.left += cellGutters[0];
	rect.top += cellGutters[1];
	rect.right -= cellGutters[2];
	rect.bottom -= cellGutters[3];
	CellData *item = info.data;
	if (!item)
		return;
	switch (item->type)
	{
	case 1:
		return;
	case 4:
	{
		cIGZBuffer *image = static_cast<cIGZBuffer *>(item->value);
		if (image)
		{
			cRZRect dest = rect;
			cRZRect source;
			image->GetBufferArea(source);
			dest.right = dest.left + source.Width();
			dest.bottom = dest.top + source.Height();
			if (info.format->alignment == 3)
			{
				dest.left = rect.left + rect.Width() / 2 - source.Width() / 2;
				dest.right = dest.left + source.Width();
			}
			else if (info.format->alignment == 4)
			{
				dest.right = rect.right;
				dest.left = dest.right - source.Width();
			}
			if (info.format->verticalAlignment == 6)
			{
				dest.top = rect.top + rect.Height() / 2 - source.Height() / 2;
				dest.bottom = dest.top + source.Height();
			}
			else if (info.format->verticalAlignment == 7)
			{
				dest.bottom = rect.bottom;
				dest.top = dest.bottom - source.Height();
			}
			if (flags & 0x20000)
				clip.right = info.bounds->right;
			if (info.buffer->Lock(0x8010))
			{
				info.buffer->Blt(image, source, dest, &clip);
				info.buffer->Unlock(0x8010);
			}
		}
		break;
	}
	case 2:
	{
		cRZString *text = static_cast<cRZString *>(item->value);
		if (text)
		{
			cIGZFont *font = info.format->font;
			int32_t style;
			uint32_t color, background;
			CalcCellDrawingParams(*text, info, rect, style, color, background);
			if (flags & 0x20000)
			{
				rect.right = info.bounds->right;
				clip.right = info.bounds->right;
			}
			if (background != kNoColor && (flags & 0x80000))
			{
				const char *pos = text->c_str();
				const char *end = pos + text->size();
				while (pos < end)
				{
					uint32_t lineWidth;
					pos += font->CalculateWordsToFitInWidth(pos, end - pos, rect.right - rect.left, &lineWidth, 2);
					cRZRect line;
					line.left = rect.left;
					line.top = rect.top;
					line.right = rect.left + lineWidth;
					line.bottom = rect.bottom;
					member6C->SetColor(ConvertNativeToPackedRGB(background));
					member6C->Fill(line);
				}
			}
			font->DrawTextParagraph(info.buffer, rect, text->c_str(), text->size(), style, color, background, &clip, 0);
		}
		break;
	}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
