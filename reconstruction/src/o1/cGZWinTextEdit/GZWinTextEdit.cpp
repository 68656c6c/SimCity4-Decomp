// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZBuffer.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinMgr.h"

cIGZWinMgr *RZGetWinMgr();   // 0x00913C46
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$009BC5CC")
bool IsSpaceChar(char c)
{
	return c == ' ' || c == '\n';
}

#pragma code_seg(".text$009BC5E1")
bool cGZWinTextEdit::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x231a1c57)
	{
		*outPtr = static_cast<cIGZWinTextEdit *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009BC60E")
void cGZWinTextEdit::ToggleCaretVisibility()
{
	if (GetFocusWindow() == (cIGZWin *)this)
	{
		caretVisible = !caretVisible;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009BC635")
void cGZWinTextEdit::MakeCaretVisible()
{
	if (GetFocusWindow() == (cIGZWin *)this)
	{
		if (!caretVisible)
		{
			caretVisible = true;
			InvalidateSelfAndParents();
		}
	}
}

#pragma code_seg(".text$009BC65C")
bool cGZWinTextEdit::StartCaretTimer(bool start)
{
	bool changed = false;
	if (start)
	{
		if (!caretTimer.IsRunning())
		{
			caretTimer.StartPeriodic(caretPeriod >> 1, static_cast<cIGZWinTextEdit *>(this));
			changed = true;
		}
	}
	else
	{
		if (caretTimer.IsRunning())
		{
			caretTimer.Stop();
			changed = true;
		}
	}
	return changed;
}

#pragma code_seg(".text$009BC6B5")
bool cGZWinTextEdit::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	if (key == 0x1b)
		return SendMsg(notificationTarget, 6, 0x1b, modifiers, 0);
	return true;
}

#pragma code_seg(".text$009BC6D8")
bool cGZWinTextEdit::GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags)
{
	if (!(editFlags & kFlagEditable))
		SendMsg(notificationTarget, 0x9b1552d7, (uint32_t)static_cast<cIGZWinTextEdit *>(this), x, y);
	return true;
}

#pragma code_seg(".text$009BC705")
bool cGZWinTextEdit::GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta)
{
	if (!IsMouseCaptured())
	{
		if (delta > 0)
		{
			for (int32_t n = delta / 100; n > 0; n--)
				ScrollLineUp();
		}
		else if (delta < 0)
		{
			for (int32_t n = delta / -100; n > 0; n--)
				ScrollLineDown();
		}
	}
	return true;
}

#pragma code_seg(".text$009BC75D")
bool cGZWinTextEdit::GZOnSetFocus(cIGZWin *lostFocus)
{
	InvalidateSelfAndParents();
	if (editFlags & kFlagNotifyOnFocus)
		SendMsg(notificationTarget, 0x9b1552da, (uint32_t)static_cast<cIGZWinTextEdit *>(this), 0, 0);
	return cGZWin::GZOnSetFocus(lostFocus);
}

#pragma code_seg(".text$009BC79D")
bool cGZWinTextEdit::GZOnKillFocus(cIGZWin *gainedFocus)
{
	InvalidateSelfAndParents();
	if (editFlags & kFlagNotifyOnLostFocus)
		SendMsg(notificationTarget, 0x9b1552d9, (uint32_t)static_cast<cIGZWinTextEdit *>(this), 0, 0);
	return cGZWin::GZOnKillFocus(gainedFocus);
}

#pragma code_seg(".text$009BC7DD")
uint32_t cGZWinTextEdit::SetFlag(uint32_t flag, bool value)
{
	if (flag == 1)
	{
		if (value)
		{
			if ((editFlags & kFlagCaretVisible) && (editFlags & kFlagEditable))
				StartCaretTimer(true);
		}
		else
			StartCaretTimer(false);
	}
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$009BC8B8")
void cGZWinTextEdit::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	if (editFlags & kFlagFill)
		InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BC8DB")
bool cGZWinTextEdit::SetFillColor(cRZColor color)
{
	bool r = cGZWin::SetFillColor(cRZColor(color));
	if (editFlags & kFlagFill)
		InvalidateSelfAndParents();
	return r;
}

#pragma code_seg(".text$009BC81C")
void cGZWinTextEdit::SetFlag(int32_t flags)
{
	int32_t current = editFlags;
	if (!(current & flags))
		SetFlags(current | flags);
}

#pragma code_seg(".text$009BC837")
void cGZWinTextEdit::ClearFlag(int32_t flags)
{
	int32_t current = editFlags;
	if (current & flags)
		SetFlags(current & ~flags);
}

#pragma code_seg(".text$009BC854")
bool cGZWinTextEdit::IsFlagSet(int32_t flags)
{
	return (editFlags & flags) != 0;
}

#pragma code_seg(".text$009BC864")
bool cGZWinTextEdit::GetScrollBarImageVertical(cIGZBuffer *&image, cRZRect &area)
{
	image = verticalScrollBarImage;
	area = verticalScrollBarImageArea;
	return image != 0;
}

#pragma code_seg(".text$009BC88E")
bool cGZWinTextEdit::GetScrollBarImageHorizontal(cIGZBuffer *&image, cRZRect &area)
{
	image = horizontalScrollBarImage;
	area = horizontalScrollBarImageArea;
	return image != 0;
}

#pragma code_seg(".text$009BC904")
bool cGZWinTextEdit::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		uint32_t key = fontStyle;
		if (!key)
			key = 0x68963c4c;
		cIGZFont *newFont = RZGetWinCtrlMgr()->SystemFont(key);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009BC94E")
bool cGZWinTextEdit::GetFontStyle(uint32_t &style)
{
	if (fontStyle)
	{
		style = fontStyle;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BC967")
bool cGZWinTextEdit::SetColor(int32_t index, cRZColor color)
{
	colors[index] = color;
	return true;
}

#pragma code_seg(".text$009BC97B")
bool cGZWinTextEdit::GetColor(int32_t index, cRZColor &color)
{
	color = colors[index];
	return true;
}

#pragma code_seg(".text$009BC991")
void cGZWinTextEdit::GetBackgroundImage(cIGZBuffer *&image, bool &edgeImage)
{
	image = backgroundImage;
	edgeImage = backgroundIsEdgeImage;
}

#pragma code_seg(".text$009BC9AC")
void cGZWinTextEdit::SetBackgroundImage(cIGZBuffer *image, bool edgeImage)
{
	bool changed = false;
	if (backgroundImage != image)
	{
		if (image)
			image->AddRef();
		if (backgroundImage)
			backgroundImage->Release();
		backgroundImage = image;
		changed = true;
	}
	if (backgroundIsEdgeImage != edgeImage)
	{
		backgroundIsEdgeImage = edgeImage;
		changed = true;
	}
	if (changed)
		InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BCA09")
void cGZWinTextEdit::SetTextGutterY(uint32_t height)
{
	if (gutterY != height)
	{
		gutterY = height;
		if (IsInitialized())
			InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009BCA39")
void cGZWinTextEdit::InsertText(char *text, uint32_t length, uint32_t line, uint32_t column)
{
	GetIndexFromLineAndColumn(line, column, column);
	InsertText(text, length, column);
}

#pragma code_seg(".text$009BCA6B")
uint32_t cGZWinTextEdit::RemoveText(uint32_t line, uint32_t column, uint32_t length, cIGZString *removed)
{
	GetIndexFromLineAndColumn(line, column, column);
	return RemoveText(column, length, removed);
}

// (startLine becomes the index of the end; the removed text is not handed back)
#pragma code_seg(".text$009BCA9D")
uint32_t cGZWinTextEdit::RemoveText(uint32_t startLine, uint32_t startColumn, uint32_t endLine, uint32_t endColumn, cIGZString *removed)
{
	GetIndexFromLineAndColumn(startLine, startColumn, startColumn);
	GetIndexFromLineAndColumn(endLine, endColumn, startLine);
	if (startColumn > startLine)
		return RemoveText(startColumn, startColumn - startLine, 0);
	else
		return RemoveText(startColumn, startLine - startColumn, 0);
}

#pragma code_seg(".text$009BCAFE")
bool cGZWinTextEdit::SetInsertMode(bool insert)
{
	if (insert)
		editFlags &= ~kFlagOverwrite;
	else
		editFlags |= kFlagOverwrite;
	return true;
}

#pragma code_seg(".text$009BCB14")
bool cGZWinTextEdit::GetInsertMode()
{
	return (editFlags & kFlagOverwrite) == 0;
}

#pragma code_seg(".text$009BCB20")
bool cGZWinTextEdit::GetInsertionIndex(uint32_t &index)
{
	index = insertion.index;
	return true;
}

#pragma code_seg(".text$009BCB2E")
bool cGZWinTextEdit::GetInsertionLineAndColumn(uint32_t &line, uint32_t &column)
{
	line = insertion.line;
	column = insertion.column;
	return true;
}

#pragma code_seg(".text$009BCB45")
bool cGZWinTextEdit::SetCaretPeriod(uint32_t period)
{
	uint32_t *current = &caretPeriod;
	*current = period;
	if (*current < 250)
		*current = 250;
	if (*current > 10000)
		*current = 10000;
	if (IsInitialized() && (editFlags & kFlagCaretVisible))
	{
		ClearFlag(kFlagCaretVisible);
		SetFlag(kFlagCaretVisible);
	}
	return true;
}

#pragma code_seg(".text$009BCB9D")
bool cGZWinTextEdit::GetCaretPeriod(uint32_t &period)
{
	period = caretPeriod;
	return true;
}

#pragma code_seg(".text$009BCBAE")
bool cGZWinTextEdit::GetSelection(uint32_t &start, uint32_t &end)
{
	start = insertion.selectionStart;
	end = insertion.selectionEnd;
	return true;
}

#pragma code_seg(".text$009BCC57")
bool cGZWinTextEdit::SetSoundID(int32_t sound, int32_t id)
{
	if (sound < 4)
	{
		soundIDs[sound] = id;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BCC74")
void cGZWinTextEdit::StartScrollTimer()
{
	if (!scrollTimer.IsRunning())
		scrollTimer.StartPeriodic(0x64, 0);
}

#pragma code_seg(".text$009BCC93")
void cGZWinTextEdit::StopScrollTimer()
{
	if (scrollTimer.IsRunning())
		scrollTimer.Stop();
}

#pragma code_seg(".text$009BCCAF")
void cGZWinTextEdit::ScrollTimerCallback(void *context)
{
	cIGZWinMgr *mgr = RZGetWinMgr();
	if (mgr)
		mgr->PostMessageToTarget(static_cast<cIGZWin *>(context), 0x631b56cd, 0, 0, 0);
}

#pragma code_seg(".text$009BD3B9")
cIGZFont *cGZWinTextEdit::GetFont()
{
	return font;
}

#pragma code_seg(".text$009BD3C0")
bool cGZWinTextEdit::SetFontColor(uint32_t color)
{
	colors[kColorText] = ConvertNativeToPackedRGB(color);
	return true;
}

#pragma code_seg(".text$009BD3E1")
bool cGZWinTextEdit::SetFontColor(int32_t index, uint32_t color)
{
	cRZColor packed(ConvertNativeToPackedRGB(color));
	return SetColor(index, packed);
}

#pragma code_seg(".text$009BD406")
bool cGZWinTextEdit::GetFontColor(int32_t index, uint32_t &color)
{
	cRZColor packed(0xff000000);
	if (GetColor(index, packed))
	{
		color = ConvertPackedRGBToNative(packed);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BD447")
bool cGZWinTextEdit::ClearFontColor(int32_t index)
{
	if (index == kColorText || index == kColorDisabled)
		colors[index] = 0xff000000;
	else if (index == kColorHighlighted)
		colors[kColorHighlighted] = 0xffffffff;
	else
		colors[index] = 0x40000000;
	return true;
}

#pragma code_seg(".text$009BD37A")
void cGZWinTextEdit::SetCaretColor(uint32_t color)
{
	colors[kColorCaret] = ConvertNativeToPackedRGB(color);
}

// (converts to a native color, unlike the other setters)
#pragma code_seg(".text$009BD495")
void cGZWinTextEdit::SetHighlightFillColor(uint32_t color)
{
	colors[kColorHighlightFill] = ConvertPackedRGBToNative(color);
}

#pragma code_seg(".text$009BD4B4")
void cGZWinTextEdit::SetOutlineUse(bool use, uint32_t color)
{
	if (use)
		editFlags |= kFlagOutline;
	else
		editFlags &= ~kFlagOutline;
	colors[kColorOutline] = ConvertNativeToPackedRGB(color);
}

#pragma code_seg(".text$009BD0AF")
void cGZWinTextEdit::MoveInsertionPositionToBeforeReturnIfNecessary()
{
	uint32_t index = insertion.index;
	if (index > 0)
	{
		uint32_t *current = &insertion.column;
		uint32_t column = *current;
		if (column > 0)
		{
			if (text.data()[index - 1] == '\n')
			{
				column--;
				index--;
				*current = column;
				insertion.index = index;
			}
		}
	}
}

#pragma code_seg(".text$009BD1CD")
bool cGZWinTextEdit::GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags)
{
	if (editFlags & kFlagEditable)
	{
		if (IsMouseCaptured())
		{
			ReleaseMouse();
			StopScrollTimer();
		}
	}
	return true;
}

#pragma code_seg(".text$009BD19B")
void cGZWinTextEdit::GetTextArea(cRZRect &area)
{
	area.Set(gutterX, gutterY, gutterX + visibleWidth, gutterY + visibleHeight);
}
#pragma code_seg(".text$009BD89D")
void cGZWinTextEdit::IncrementInsertionPositionByWord(int32_t count)
{
	if (text.size() == 0)
		return;
	if (count > 0)
	{
		for (int32_t i = 0; i < count; i++)
		{
			int32_t last = text.size() - 1;
			int32_t index = insertion.index;
			if (index < last)
			{
				const char *characters = &text[0];
				do
				{
					if (IsSpaceChar(characters[index]) && !IsSpaceChar(characters[index + 1]))
					{
						insertion.index = index + 1;
						goto nextForward;
					}
					index++;
				} while (index < last);
			}
			insertion.index = text.size();
			break;
		nextForward:;
		}
	}
	else if (count < 0)
	{
		for (int32_t i = 0; i > count; i--)
		{
			int32_t index = insertion.index - 1;
			if (index > 0)
			{
				const char *characters = &text[0];
				do
				{
					if (IsSpaceChar(characters[index - 1]) && !IsSpaceChar(characters[index]))
					{
						insertion.index = index;
						goto nextBackward;
					}
					index--;
				} while (index > 0);
			}
			insertion.index = 0;
			break;
		nextBackward:;
		}
	}
	else
		return;
	if ((int32_t)insertion.index < 0)
		insertion.index = 0;
	else if (insertion.index > text.size())
		insertion.index = text.size();
	GetLineAndColumnFromIndex(insertion.line, insertion.column, insertion.index);
}

// Selects the word at the caret.
#pragma code_seg(".text$009BE6CE")
bool cGZWinTextEdit::SelectCurrentWord()
{
	if (!text.empty())
	{
		if (IsSpaceChar(text[insertion.index]))
		{
			if (insertion.index <= 0 || IsSpaceChar(text[insertion.index - 1]))
				goto done;
			insertion.selectionStart = insertion.selectionEnd = insertion.index = insertion.index - 1;
		}
		while (insertion.selectionStart > 0)
		{
			if (IsSpaceChar(text[insertion.selectionStart - 1]))
				break;
			insertion.selectionStart--;
		}
		while (insertion.selectionEnd < text.size())
		{
			if (IsSpaceChar(text[insertion.selectionEnd]))
				break;
			insertion.index = insertion.selectionEnd = insertion.selectionEnd + 1;
		}
		FixInsertionPositionIfBroken();
	done:
		PutInsertionPositionInView();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cGZWinTextEdit/GZWinTextEdit.cpp
// merge-vas: 009BD89D 009BE6CE
