// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

uint32_t RZCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9
uint32_t RZCountChars(const char *text, uint32_t length, int encoding);   // 0x009107D8
uint32_t RZCharsToBytes(const char *text, uint32_t count, int encoding);   // 0x00910855

#pragma code_seg(".text$009BF162")
void cGZWinTextEdit::GetLineAndColumnFromPosition(uint32_t &line, uint32_t &column, int32_t x, int32_t y)
{
	cRZString *shown = &text;
	uint32_t shownMode = characterSet;
	if (editFlags & kFlagPassword)
	{
		uint32_t count = RZCountChars(text.data(), text.size(), characterSet);
		if (passwordText.size() != count)
			passwordText.resize(count, passwordCharacter);
		shown = &passwordText;
		shownMode = 0;
	}
	if (y < 0)
	{
		x = 0;
		y = 0;
	}
	if (x < 0)
		x = 0;
	x -= gutterX;
	if (y < 0)
		y = 0;
	x += GetHorizontalScrollPixels();
	line = firstVisibleLine;
	line += y / lineHeight;
	if (line >= lineStarts.size())
		line = lineStarts.size() - 1;
	if (shown->empty())
	{
		column = 0;
		line = 0;
		return;
	}
	char *start = shown->begin() + lineStarts[line];
	uint32_t length = GetCharacterCountOfLine(line);
	int32_t previousWidth = 0;
	for (column = 0; column < length;)
	{
		int32_t step = RZCharLength(start + column, shown->size() - lineStarts[line] - column, shownMode);
		column += step;
		int32_t width = font->GetStringWidth(start, column);
		if (x < width)
		{
			if (x - previousWidth - 1 < width - x)
				column -= step;
			if (editFlags & kFlagPassword)
				column = RZCharsToBytes(text.data(), column, characterSet);
			return;
		}
		previousWidth = width;
	}
	column = length;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
