// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"
#include "cIGZWinScrollbar.h"
#include "cIGZBuffer.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

// (RemoveScrollBar has no return statement)
#pragma warning(disable: 4716)

// slots that are not used here
template <int N> struct Unused {};
template <int N> struct Slots : Slots<N - 1> { virtual void vfn(Unused<N>) = 0; };
template <> struct Slots<3> : cIGZUnknown {};

class cIGZClipboardManager : public cIGZUnknown {};
typedef cRZSysServPtrGame<cIGZWinMgr, 0x000005A4, 0xA417445E> cWinMgrPtr;   // 0x004177C0, 0x004177F0

struct cTESvcB : Slots<8>
{
	virtual bool Use(cIGZUnknown *sound) = 0;   // slot 8
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2C() = 0;
	virtual void vfn_0x30() = 0;
	virtual bool Get(uint32_t kind, uint32_t iid, cIGZUnknown **sound, uint32_t id, uint32_t, uint32_t, uint32_t) = 0;   // slot 13
};
cTESvcB *RZGetTESvcB();   // 0x00913C9E

uint32_t GetCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9
uint32_t GetPreviousCharLength(const char *text, uint32_t length, int encoding);   // 0x0091073C
uint32_t GetComposedCharLength(const char *text, uint32_t length, int encoding);   // 0x00912588
uint32_t GetPreviousComposedCharLength(const char *text, uint32_t length, int encoding);   // 0x00912632

#pragma code_seg(".text$009BCCCE")
void cGZWinTextEdit::DoCursorScroll()
{
	if (IsMouseCaptured())
	{
		int32_t w = GetW();
		int32_t h = GetH();
		int32_t x, y;
		winMgr->GetCursorRelativePosition(this, x, y);
		if (y < -2)
		{
			if (ScrollLineUp())
				GZOnMouseMove(x, lineHeight >> 1, 0);
		}
		else if (y >= h + 2)
		{
			if (ScrollLineDown())
				GZOnMouseMove(x, h - (lineHeight >> 1), 0);
		}
		else if (x < -2)
		{
			if (ScrollLeft())
				GZOnMouseMove(0, y, 0);
		}
		else if (x >= w + 2)
		{
			if (ScrollRight())
				GZOnMouseMove(GetW(), y, 0);
		}
	}
}

#pragma code_seg(".text$009BCDBA")
bool cGZWinTextEdit::RemoveScrollBar(bool vertical, bool horizontal)
{
	bool removed = false;
	if (vertical && verticalScrollBar)
	{
		cIGZWinScrollbar *scrollBar = verticalScrollBar;
		removed = true;
		ChildDelete(scrollBar->AsIGZWin());
		verticalScrollBar->Release();
		verticalScrollBar = 0;
	}
	if (horizontal && horizontalScrollBar)
	{
		cIGZWinScrollbar *scrollBar = horizontalScrollBar;
		removed = true;
		ChildDelete(scrollBar->AsIGZWin());
		horizontalScrollBar->Release();
		horizontalScrollBar = 0;
	}
	if (removed)
		RecalculateAll();
}

#pragma code_seg(".text$009BD003")
bool cGZWinTextEdit::Shutdown()
{
	font = 0;
	if (caretTimer.IsRunning())
		caretTimer.Stop();
	if (scrollTimer.IsRunning())
		scrollTimer.Stop();
	if (verticalScrollBar)
	{
		verticalScrollBar->Release();
		verticalScrollBar = 0;
	}
	if (horizontalScrollBar)
	{
		horizontalScrollBar->Release();
		horizontalScrollBar = 0;
	}
	if (verticalScrollBarImage)
	{
		verticalScrollBarImage->Release();
		verticalScrollBarImage = 0;
	}
	if (horizontalScrollBarImage)
	{
		horizontalScrollBarImage->Release();
		horizontalScrollBarImage = 0;
	}
	if (clipboard)
	{
		clipboard->Release();
		clipboard = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009BD0E1")
bool cGZWinTextEdit::DoMessage(cGZMessage &msg)
{
	int32_t value;
	int32_t *position;
	cIGZWinScrollbar *scrollBar;
	switch (msg.type)
	{
	case 3:
		if (msg.data1 == 0x887113a3)
		{
			switch (msg.data2)
			{
			case 0:
				scrollBar = verticalScrollBar;
				if (scrollBar)
				{
					value = scrollBar->GetValue();
					position = &firstVisibleLine;
					goto common;
				}
				goto ok;
			case 1:
				scrollBar = horizontalScrollBar;
				if (scrollBar)
				{
					value = scrollBar->GetValue();
					position = &horizontalScroll;
				common:
					if (value != *position)
					{
						*position = value;
						InvalidateSelfAndParents();
					}
				}
				goto ok;
			}
		}
		break;
	case 0x631b56cc:
		ToggleCaretVisibility();
		goto ok;
	case 0x631b56cd:
		DoCursorScroll();
		goto ok;
	}
	goto dflt;
ok:
	return true;
dflt:
	return cGZWin::DoMessage(msg);
}

#pragma code_seg(".text$009BD16C")
void cGZWinTextEdit::CaretTimerCallback(void *context)
{
	cWinMgrPtr windowManager;
	cIGZWinMgr *manager = windowManager;
	if (manager)
		manager->PostMessageToTarget(static_cast<cIGZWin *>(context), 0x631b56cc, 0, 0, 0);
}

#pragma code_seg(".text$009BD510")
void cGZWinTextEdit::GetIndexFromPosition(uint32_t &index, int32_t x, int32_t y)
{
	if (text.size() == 0)
		index = 0;
	else
	{
		// (the line and the column replace the position)
		GetLineAndColumnFromPosition(reinterpret_cast<uint32_t &>(y), reinterpret_cast<uint32_t &>(x), x, y);
		index = lineStarts[y] + x;
	}
}

#pragma code_seg(".text$009BD554")
uint32_t cGZWinTextEdit::GetCharacterCountOfLine(uint32_t line)
{
	if (text.empty())
		return 0;
	uint32_t count = lineStarts.size();
	if (line >= count - 1)
		return text.size() - lineStarts[count - 1];
	return lineStarts[line + 1] - lineStarts[line];
}

#pragma code_seg(".text$009BD593")
void cGZWinTextEdit::GetLineAndColumnFromIndex(uint32_t &line, uint32_t &column, uint32_t index)
{
	uint32_t i = 0;
	uint32_t count = lineStarts.size();
	uint32_t t;
	if (count && !text.empty() && index)
	{
		count--;
		if (count)
		{
			do
			{
				if (lineStarts[i] <= index)
				{
					if (lineStarts[i + 1] > index)
					{
						line = i;
						t = index - lineStarts[i];
						goto store;
					}
					i++;
				}
			} while (i < count);
		}
		if (text[index - 1] == '\n')
		{
			line = i;
			column = 0;
			return;
		}
		line = count;
		t = index - lineStarts[count];
	store:
		column = t;
	}
	else
	{
		column = 0;
		line = 0;
	}
}

#pragma code_seg(".text$009BD66E")
bool cGZWinTextEdit::SetInsertionIndex(uint32_t index)
{
	if (index > text.size() || index == (uint32_t)-1)
		index = text.size();
	insertion.index = index;
	GetLineAndColumnFromIndex(insertion.line, insertion.column, index);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009BD6B4")
bool cGZWinTextEdit::SetInsertionLineAndColumn(uint32_t line, uint32_t column)
{
	if (lineStarts.empty())
	{
		insertion.index = 0;
		insertion.column = 0;
		insertion.line = 0;
	}
	else
	{
		if (line >= lineStarts.size())
			line = lineStarts.size() - 1;
		uint32_t length = GetCharacterCountOfLine(line);
		if (column > length)
			column = length;
		insertion.column = column;
		insertion.line = line;
		GetIndexFromLineAndColumn(line, column, insertion.index);
	}
	return true;
}

#pragma code_seg(".text$009BD71A")
void cGZWinTextEdit::IncrementInsertionPositionByComposedCharacter(int32_t count)
{
	if (characterSet != 8 && characterSet < 100)
		insertion.index += count;
	else
	{
		while (count > 0)
		{
			insertion.index += GetComposedCharLength(text.c_str() + insertion.index, text.size() - insertion.index, characterSet);
			count--;
		}
		if (count < 0)
		{
			count = -count;
			do
			{
				insertion.index -= GetPreviousComposedCharLength(text.c_str() + insertion.index, insertion.index, characterSet);
			} while (--count);
		}
	}
	if ((int32_t)insertion.index < 0)
		insertion.index = 0;
	else if (insertion.index > text.size())
		insertion.index = text.size();
	GetLineAndColumnFromIndex(insertion.line, insertion.column, insertion.index);
}

#pragma code_seg(".text$009BD7FA")
void cGZWinTextEdit::IncrementInsertionPosition(int32_t count)
{
	if (characterSet != 8 && characterSet != 100)
		insertion.index += count;
	else
	{
		if (count > 0)
		{
			int32_t left = count;
			do
			{
				insertion.index += GetCharLength(text.c_str() + insertion.index, text.size() - insertion.index, characterSet);
			} while (--left);
		}
		else if (count < 0)
		{
			int32_t left = -count;
			do
			{
				insertion.index -= GetPreviousCharLength(text.c_str() + insertion.index, insertion.index, characterSet);
			} while (--left);
		}
	}
	if ((int32_t)insertion.index < 0)
		insertion.index = 0;
	else if (insertion.index > text.size())
		insertion.index = text.size();
	GetLineAndColumnFromIndex(insertion.line, insertion.column, insertion.index);
}

#pragma code_seg(".text$009BD997")
bool cGZWinTextEdit::SetSelection(uint32_t start, uint32_t end)
{
	if (start > text.size())
		start = text.size();
	if (end > text.size())
		end = text.size();
	insertion.index = insertion.selectionEnd = end;
	insertion.selectionStart = start;
	GetLineAndColumnFromIndex(insertion.line, insertion.column, end);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009BD9F2")
bool cGZWinTextEdit::PlaySoundA(uint32_t sound)
{
	uint32_t *soundID = &soundIDs[sound];
	if (*soundID)
	{
		cTESvcB *service = RZGetTESvcB();
		if (service)
		{
			cIGZUnknown *instance = 0;
			if (service->Get(5, 0x5b523ba4, &instance, *soundID, 0, 0, 0))
			{
				bool played = service->Use(instance);
				if (instance)
					instance->Release();
				return played;
			}
			if (instance)
				instance->Release();
		}
	}
	return false;
}

#pragma code_seg(".text$009BDA65")
void cGZWinTextEdit::FixInsertionPositionIfBroken()
{
	if (text.empty())
	{
		insertion.line = insertion.column = insertion.index = insertion.selectionStart = insertion.selectionEnd = 0;
		return;
	}
	if (insertion.index > text.size())
		insertion.index = text.size();
	GetLineAndColumnFromIndex(insertion.line, insertion.column, insertion.index);
	if (insertion.selectionEnd > text.size())
		insertion.selectionEnd = text.size();
}

#pragma code_seg(".text$009BDCD1")
void cGZWinTextEdit::SetScrollBarValues(bool rangeToo)
{
	if (verticalScrollBar)
	{
		if (rangeToo && visibleLineCount)
		{
			int32_t range = GetLineCount() - visibleLineCount;
			if (range < 0)
				range = 0;
			verticalScrollBar->SetMinMax(0, range);
			verticalScrollBar->SetLineAndPageCount(range, GetLineCount() / visibleLineCount + 1);
		}
		verticalScrollBar->SetValue(firstVisibleLine);
	}
	if (horizontalScrollBar)
	{
		if (rangeToo && visibleLineCount)
		{
			int32_t w = GetPixelWidthOfLongestLine(true);
			int32_t range = w - visibleWidth;
			if (range < 0)
				range = 0;
			horizontalScrollBar->SetMinMax(0, range);
			horizontalScrollBar->SetLineAndPageCount(range, w / visibleWidth + 1);
		}
		horizontalScrollBar->SetValue(horizontalScroll);
	}
}

#pragma code_seg(".text$009BDDC2")
uint32_t cGZWinTextEdit::GetHorizontalScrollPixels()
{
	if (editFlags & kFlagSingleLine)
	{
		cIGZFont *currentFont = font;
		char *characters = &text[0];
		return currentFont->GetStringWidth(characters, firstVisibleColumn);
	}
	return horizontalScroll;
}

#pragma code_seg(".text$009BDE57")
bool cGZWinTextEdit::ScrollLineUp()
{
	if (firstVisibleLine > 0)
	{
		firstVisibleLine--;
		SetScrollBarValues(false);
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BDE87")
bool cGZWinTextEdit::ScrollLineDown()
{
	if ((int32_t)(lineStarts.size() - visibleLineCount - firstVisibleLine) > 0)
	{
		firstVisibleLine++;
		SetScrollBarValues(false);
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BDEC9")
bool cGZWinTextEdit::ScrollLeft()
{
	if (editFlags & kFlagSingleLine)
	{
		if (firstVisibleColumn > 0)
			firstVisibleColumn -= GetPreviousCharLength(text.c_str() + firstVisibleColumn, firstVisibleColumn, characterSet);
	}
	else
	{
		if (!horizontalScrollBar && (editFlags & kFlagWrap))
			return true;
		if (horizontalScroll > 0)
			horizontalScroll -= lineHeight;
		SetScrollBarValues(false);
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009BDF39")
bool cGZWinTextEdit::ScrollRight()
{
	if (editFlags & kFlagSingleLine)
	{
		if ((uint32_t)firstVisibleColumn < text.size())
			firstVisibleColumn += GetCharLength(text.c_str() + firstVisibleColumn, text.size() - firstVisibleColumn, characterSet);
	}
	else
	{
		if (!horizontalScrollBar && (editFlags & kFlagWrap))
			return true;
		if (horizontalScroll <= visibleWidth)
			horizontalScroll += lineHeight;
		if (horizontalScroll > visibleWidth)
			horizontalScroll = visibleWidth;
		SetScrollBarValues(false);
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009BE009")
bool cGZWinTextEdit::ScrollToEnd()
{
	if ((int32_t)(lineStarts.size() - visibleLineCount - firstVisibleLine) > 0)
	{
		firstVisibleLine = lineStarts.size() - visibleLineCount;
		firstVisibleColumn = 0;
		horizontalScroll = 0;
		SetScrollBarValues(false);
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BE063")
bool cGZWinTextEdit::ScrollPageUp()
{
	if (firstVisibleLine)
	{
		if (firstVisibleLine >= visibleLineCount)
			firstVisibleLine = firstVisibleLine - visibleLineCount;
		else
			firstVisibleLine = 0;
		SetScrollBarValues(false);
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BE0A9")
bool cGZWinTextEdit::ScrollPageDown()
{
	if ((int32_t)(lineStarts.size() - visibleLineCount - firstVisibleLine) > 0)
	{
		if ((uint32_t)firstVisibleLine < lineStarts.size() - visibleLineCount)
			firstVisibleLine = visibleLineCount + firstVisibleLine;
		else
			firstVisibleLine = lineStarts.size() - 1;
		SetScrollBarValues(false);
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BE2DB")
void cGZWinTextEdit::GetText(char *target, uint32_t *length)
{
	if (*length > text.size())
		*length = text.size();
	text.copy(target, *length, 0);
}
#pragma code_seg()
