// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"
#include <algorithm>

uint32_t GetCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9
uint32_t GetComposedCharLength(const char *text, uint32_t length, int encoding);   // 0x00912588

extern int32_t gTELayoutDepth;   // 0x00BAC098

#pragma code_seg(".text$009BF578")
uint32_t cGZWinTextEdit::RemoveBadCharacters(cRZString &text)
{
	uint32_t length = text.size();
	uint32_t removed = RemoveBadCharacters(text.begin(), length);
	if (length != text.size())
		text.resize(length, 0);
	return removed;
}

#pragma code_seg(".text$009BF776")
bool cGZWinTextEdit::RemoveChar(uint32_t index, bool backwards, cIGZString *removed)
{
	if (index >= text.size())
		index = text.size() - 1;
	uint32_t length = backwards ? GetCharLength(text.data() + index, text.size() - index, characterSet) : GetComposedCharLength(text.data() + index, text.size() - index, characterSet);
	if (removed)
		removed->FromChar(text.data() + index, length);
	text.erase(index, length);
	if (backwards)
		IncrementInsertionPosition(-1);
	insertion.index = index;
	GetLineAndColumnFromIndex(insertion.line, insertion.column, index);
	CalculateAllLineLengths(insertion.line - 1);
	SetScrollBarValues(true);
	GetLineAndColumnFromIndex(insertion.line, insertion.column, insertion.index);
	int32_t excess = firstVisibleLine - lineStarts.size() + visibleLineCount;
	if (excess > 0 && firstVisibleLine > 0)
	{
		firstVisibleLine -= std::min(excess, firstVisibleLine);
		SetScrollBarValues(false);
	}
	PutInsertionPositionInView();
	TestForPossibleScrollBarAdditionOrRemoval();
	if (lineStarts.size() <= (uint32_t)visibleLineCount)
	{
		firstVisibleLine = 0;
		SetScrollBarValues(false);
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009BF8A8")
uint32_t cGZWinTextEdit::RemoveText(uint32_t index, uint32_t length, cIGZString *removed)
{
	if (index >= text.size())
		return 0;
	if (length + index > text.size())
	{
		uint32_t size = text.size();
		length = size - index;
	}
	if (removed)
		removed->FromChar(text.data() + index, length);
	text.erase(index, length);
	insertion.index = index;
	GetLineAndColumnFromIndex(insertion.line, insertion.column, index);
	CalculateAllLineLengths(insertion.line - 1);
	SetScrollBarValues(true);
	int32_t excess = visibleLineCount - lineStarts.size() + firstVisibleLine;
	if (excess > 0 && firstVisibleLine > 0)
	{
		firstVisibleLine -= std::min(excess, firstVisibleLine);
		SetScrollBarValues(false);
	}
	PutInsertionPositionInView();
	TestForPossibleScrollBarAdditionOrRemoval();
	InvalidateSelfAndParents();
	return length;
}

#pragma code_seg(".text$009BF98B")
void cGZWinTextEdit::RecalculateAll()
{
	if (IsInitialized())
	{
		if (font)
			lineHeight = font->GetLineHeight();
		else
			lineHeight = 16;
		int32_t height = CalculateVisibleHeight();
		visibleHeight = height;
		visibleLineCount = (uint32_t)height / lineHeight;
		if (visibleLineCount == 0 && height > 0)
			visibleLineCount = 1;
		visibleWidth = CalculateVisibleWidth();
		CalculateAllLineLengths(0);
		SetScrollBarValues(true);
		FixInsertionPositionIfBroken();
		if (lineStarts.empty())
			firstVisibleLine = 0;
		else if ((uint32_t)firstVisibleLine >= lineStarts.size())
			firstVisibleLine = lineStarts.size() - 1;
		if (gTELayoutDepth < 1)
		{
			gTELayoutDepth++;
			TestForPossibleScrollBarAdditionOrRemoval();
			gTELayoutDepth--;
		}
	}
}

#pragma code_seg()
