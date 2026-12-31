// flags: o1
// cGZWinTextEdit::GZPaint: background, the visible lines with the selection, the caret and the outline.
// GetHorizontalLineMetrics (0x009BDB83, as integrated) stands above it: the original saw its body.
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"
#include "cIGZWinScrollbar.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"
#include <algorithm>

uint32_t RZCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9
uint32_t RZCountChars(const char *text, uint32_t length, int encoding);   // 0x009107D8

void RZDrawBltEdge(cIGZDrawContext *context, cIGZBuffer *image, cRZRect *source, cRZRect *target, bool flag);   // 0x008D8800
void RZDrawRectangleOutline(cIGZDrawContext *context, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360

// codegen-only: a helper with two returns; testing the flag in place swaps two subtractions at 0x009BF09C (rel 0.002)
inline bool IsPasswordEdit(int32_t editFlags)
{
	if (editFlags & cGZWinTextEdit::kFlagPassword)
		return true;
	return false;
}

#pragma code_seg(".text$009BDB83")
// The part of a line that is visible at a horizontal scroll position: the text index of its first character and of its
// end, and how far the first character starts to the left of the text area.
// Both loops step the same variable `offset`: the operand order of the lea at 0x009BDCAD (edi + ebx) needs a variable that
// was first set before lineText; one of its own that is first set in the second loop gives ebx + edi.
void cGZWinTextEdit::GetHorizontalLineMetrics(uint32_t line, uint32_t scroll, uint32_t &start, uint32_t &end, int32_t &indent)
{
	uint32_t offset = 0;
	uint32_t step = 0;
	uint32_t width = 0;
	uint32_t previousWidth = 0;
	uint32_t length = GetCharacterCountOfLine(line);
	uint32_t first = lineStarts[line];
	char *lineText = text.begin() + first;
	if (scroll > 0)
	{
		offset = step = RZCharLength(lineText, length, characterSet);
		while (offset < length)
		{
			previousWidth = width;
			width = font->GetStringWidth(lineText, offset);
			if (width > scroll)
				break;
			step = RZCharLength(lineText + offset, length - offset, characterSet);
			offset += step;
		}
	}
	start = first - step + offset;
	indent = previousWidth - scroll;
	uint32_t last = start;
	if (last < first + length)
	{
		uint32_t room = visibleWidth - indent;
		uint32_t begin = last - first;
		offset = begin + RZCharLength(lineText + begin, length - begin, characterSet);
		while (offset < length)
		{
			if (font->GetStringWidth(lineText + begin, offset - begin) >= room)
				break;
			offset += RZCharLength(lineText + offset, length - offset, characterSet);
		}
		last = first + offset;
	}
	end = last;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

#pragma code_seg(".text$009BEA28")
bool cGZWinTextEdit::GZPaint()
{
	uint32_t line = firstVisibleLine;
	uint32_t endLine = visibleLineCount + line;
	uint32_t lineStart = 0;
	uint32_t lineEnd = 0;
	int32_t extraX = 0;
	bool focused = GetFocusWindow() == static_cast<cIGZWin *>(this);
	uint32_t foreground = ConvertPackedRGBToNative(colors[kColorText]);
	uint32_t background = ConvertPackedRGBToNative(colors[kColorTextBackground]);
	uint32_t selectedForeground = ConvertPackedRGBToNative(colors[kColorHighlighted]);
	uint32_t selectedBackground = ConvertPackedRGBToNative(colors[kColorHighlightedBackground]);
	uint32_t selA = insertion.selectionStart;
	uint32_t selB = insertion.selectionEnd;
	cRZString *str = &text;
	if (IsPasswordEdit(editFlags))
	{
		uint32_t maskLength = RZCountChars(text.c_str(), text.size(), characterSet);
		if (passwordText.size() != maskLength)
			passwordText.resize(maskLength, passwordCharacter);
		str = &passwordText;
		selA = RZCountChars(text.c_str(), insertion.selectionStart, characterSet);
		selB = RZCountChars(text.c_str(), insertion.selectionEnd, characterSet);
	}
	uint32_t scrollPixels = GetHorizontalScrollPixels();
	if (endLine > lineStarts.size())
		endLine = lineStarts.size();
	if (editFlags & kFlagFill)
	{
		if (backgroundImage)
		{
			cRZRect rcSrc = *backgroundImage->GetBufferArea();
			if (backgroundIsEdgeImage)
			{
				rcSrc.right /= 3;
				rcSrc.bottom /= 3;
				cRZRect rcDst = rect24;
				if (verticalScrollBar)
					rcDst.right -= static_cast<cIGZWinScrollbar *>(verticalScrollBar)->AsIGZWin()->GetW();
				if (horizontalScrollBar)
					rcDst.bottom -= static_cast<cIGZWinScrollbar *>(horizontalScrollBar)->AsIGZWin()->GetH();
				RZDrawBltEdge(member6C, backgroundImage, &rcSrc, &rcDst, true);
			}
			else
				member6C->BltTiled(backgroundImage, rcSrc, rect24, 0, 0);
		}
		else
		{
			member6C->SetColor(GetFillColorRGB());
			member6C->Fill(rect24);
		}
	}
	if (visibleWidth != 0)
	{
		int32_t y = rect24.top + gutterY;
		if (line < endLine)
		{
			do
			{
				int32_t x0 = rect24.left + gutterX;
				uint32_t lineOffset = lineStarts[line];
				uint32_t len;
				if (!horizontalScrollBar && (editFlags & kFlagWrap) && !(editFlags & kFlagSingleLine))
				{
					len = GetCharacterCountOfLine(line);
					lineStart = lineOffset;
					lineEnd = lineOffset + len;
				}
				else
				{
					GetHorizontalLineMetrics(line, scrollPixels, lineStart, lineEnd, extraX);
					len = lineEnd - lineStart;
					x0 += extraX;
				}
				if (len != 0)
				{
					uint32_t drawLength = str->begin()[lineEnd] == '\n' ? len - 1 : len;
					uint32_t selTo = 0;
					uint32_t selFrom = 0;
					if (insertion.selectionStart != insertion.selectionEnd)
					{
						int32_t lo = std::min(selA, selB);
						int32_t hi = std::max(selA, selB);
						if ((uint32_t)hi > lineStart && (uint32_t)lo < lineStart + drawLength)
						{
							selFrom = std::max((int32_t)lineStart, lo);
							selTo = std::min((int32_t)(drawLength + lineStart), hi);
						}
					}
					cRZRect rc = rect24;
					if (verticalScrollBar)
						rc.right -= static_cast<cIGZWinScrollbar *>(verticalScrollBar)->AsIGZWin()->GetW();
					if (horizontalScrollBar)
						rc.bottom -= static_cast<cIGZWinScrollbar *>(horizontalScrollBar)->AsIGZWin()->GetH();
					rc.Inset(gutterX, gutterY);
					if ((focused || (editFlags & kFlagAlwaysShowSelection)) && selFrom != selTo && selTo > lineStart && selFrom <= lineEnd)
					{
						cIGZFont *lineFont = font;
						uint32_t w = lineFont->GetStringWidth(str->begin() + lineStart, drawLength);
						if (selFrom > lineStart || selTo < drawLength + lineStart)
						{
							font->DrawTextLine(member68, x0, y, str->begin() + lineStart, drawLength, foreground, background, &rc, 0);
							uint32_t pre;
							if (selFrom - lineStart != 0)
								pre = font->GetStringWidth(str->begin() + lineStart, selFrom - lineStart);
							else
								pre = 0;
							uint32_t selW = font->GetStringWidth(str->begin() + selFrom, selTo - selFrom);
							cRZRect rcH(x0 + pre, y, selW + pre + x0, lineHeight + y);
							member6C->SetColor(colors[kColorHighlightFill]);
							member6C->Fill(rcH);
							font->DrawTextLine(member68, rcH.left, rcH.top, str->begin() + selFrom, selTo - selFrom, selectedForeground, selectedBackground, &rc, 0);
						}
						else
						{
							cRZRect rcH(x0, y, w + x0, lineHeight + y);
							member6C->SetColor(colors[kColorHighlightFill]);
							member6C->Fill(rcH);
							font->DrawTextLine(member68, x0, y, str->begin() + lineStart, drawLength, selectedForeground, selectedBackground, &rc, 0);
						}
					}
					else
						font->DrawTextLine(member68, x0, y, str->begin() + lineStart, drawLength, foreground, background, &rc, 0);
				}
				y += lineHeight;
				line++;
			} while (line < endLine);
		}
		if (caretVisible && focused && insertion.line >= firstVisibleLine && insertion.line < visibleLineCount + firstVisibleLine)
		{
			char *p;
			if (lineStarts.empty())
				p = str->begin();
			else
				p = str->begin() + lineStarts[insertion.line];
			int32_t cx = rect24.left + gutterX + font->GetStringWidth(p, insertion.column) - scrollPixels;
			if (cx >= rect24.left + gutterX)
			{
				uint32_t cw = (lineHeight < 0x18) ? 1 : 2;
				int32_t right = rect24.right;
				if (cx >= right && (editFlags & kFlagWrap))
					cx = right - gutterX - cw;
				if (cx < right - gutterX)
				{
					int32_t top = rect24.top + gutterY + (insertion.line - firstVisibleLine) * lineHeight;
					int32_t bottom = lineHeight + top;
					if (top < rect24.top + 1)
						top = rect24.top + 1;
					if (bottom >= rect24.bottom - 1)
						bottom = rect24.bottom - 1;
					member6C->SetColor(colors[kColorCaret]);
					member6C->SetLineThickness((float)cw);
					member6C->Line(cx, top, cx, bottom);
					member6C->SetLineThickness(1.0f);
				}
			}
		}
	}
	if ((editFlags & kFlagOutline) && focused)
		RZDrawRectangleOutline(member6C, &rect24, colors[kColorOutline], 1);
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
