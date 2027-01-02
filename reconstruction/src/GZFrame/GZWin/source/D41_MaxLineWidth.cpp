// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009BDB00")
uint32_t cGZWinTextEdit::GetPixelWidthOfLongestLine(bool all)
{
	uint32_t widest = 0;
	uint32_t line, end;
	if (all)
	{
		line = 0;
		end = lineStarts.size();
	}
	else
	{
		line = firstVisibleLine;
		end = visibleLineCount + line;
	}
	for (uint32_t i = line; i < end; i++)
	{
		char *p = &text[0] + lineStarts[i];
		uint32_t len = GetCharacterCountOfLine(i);
		uint32_t w = font->GetStringWidth(p, len);
		if (w > widest)
			widest = w;
	}
	return widest;
}

#pragma code_seg()
