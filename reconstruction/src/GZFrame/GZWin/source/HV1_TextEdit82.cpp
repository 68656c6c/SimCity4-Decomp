// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

uint32_t GetCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9

#pragma code_seg(".text$009BE179")
void cGZWinTextEdit::GetColumnFromPosition(uint32_t line, uint32_t &column, int32_t x)
{
	x += GetHorizontalScrollPixels() - gutterX;
	if (!lineStarts.empty() && x > 0)
	{
		column = 0;
		uint32_t length = GetCharacterCountOfLine(line);
		char *p = &text[0] + lineStarts[line];
		const char *end = &text[0] + text.size();
		while (column < length)
		{
			uint32_t n = GetCharLength(p + column, end - column - p, characterSet);
			if (x <= (int32_t)font->GetStringWidth(p, column + n))
				return;
			column += n;
		}
		column = length;
	}
	else
		column = 0;
}

#pragma code_seg(".text$009BE239")
void cGZWinTextEdit::GetPositionFromLineAndColumn(uint32_t line, uint32_t column, int32_t &x, int32_t &y)
{
	uint32_t count = lineStarts.size();
	if (count)
	{
		if (line >= count)
			line = count - 1;
		char *p = &text[0] + lineStarts[line];
		if (lineStarts[line] + column >= text.size())
			column = text.size() - lineStarts[line];
		x = font->GetStringWidth(p, column) + gutterX;
		y = (line - firstVisibleLine) * lineHeight + gutterY;
	}
	else
	{
		x = gutterX;
		y = gutterY;
	}
	x -= GetHorizontalScrollPixels();
}

#pragma code_seg()

// (009BE6CE: defined in another integrated source)

#pragma code_seg(".text$009BE7AF")
bool cGZWinTextEdit::TestForPossibleScrollBarAdditionOrRemoval()
{
	if (editFlags & kFlagVerticalScrollBar)
	{
		if (lineStarts.size() > (uint32_t)visibleLineCount && visibleWidth && visibleHeight)
		{
			if (!verticalScrollBar)
				AddScrollBar(true, false);
		}
		else if (verticalScrollBar)
			RemoveScrollBar(true, false);
	}
	if ((editFlags & kFlagHorizontalScrollBar) && !(editFlags & kFlagWrap))
	{
		int32_t width = GetPixelWidthOfLongestLine(true);
		if (width > visibleWidth && visibleWidth && visibleHeight)
		{
			if (!horizontalScrollBar)
				AddScrollBar(false, true);
		}
		else if (horizontalScrollBar)
			RemoveScrollBar(false, true);
	}
	return true;
}

// (009BE945: defined in another integrated source)

// (009BE99F: defined in another integrated source)

#pragma code_seg()
