// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZCursor.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

class cIGZClipboardManager : public cIGZUnknown {};
typedef cRZSysServPtrGame<cIGZClipboardManager, 0x07EC0010, 0x27EBFFFD> cClipboardManagerPtr;   // 0x004D7B30, 0x004D7B60

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72
int RZGetEncoding();   // 0x00940DA8

#pragma code_seg(".text$009BFB9C")
bool cGZWinTextEdit::Init()
{
	if (!IsInitialized())
	{
		cGZWin::Init();
		if (!font)
		{
			cIGZWinCtrlMgr *controls = RZGetWinCtrlMgr();
			if (controls)
			{
				uint32_t style = fontStyle;
				if (!style)
					style = 0x68963c4c;
				cIGZFont *newFont = controls->SystemFont(style);
				if (!newFont)
					newFont = controls->SystemFont(0x68963c4c);
				static_cast<cIGZWinTextEdit *>(this)->SetFont(newFont);
			}
		}
		lineStarts.reserve(16);
		visibleWidth = CalculateVisibleWidth();
		if (editFlags & kFlagEditable)
			SetCursor(GetCursorManager()->GetCursor(3), false);
		if (IsVisible() && (editFlags & kFlagCaretVisible) && (editFlags & kFlagEditable))
			StartCaretTimer(true);
		characterSet = RZGetEncoding();
		if (!clipboard)
		{
			cClipboardManagerPtr manager;
			clipboard = manager;
			if (clipboard)
				clipboard->AddRef();
		}
		RecalculateAll();
	}
	return true;
}

#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
// improves: 009BFB9C
// cleaner: volatile and generator scaffolding replaced by plain C++ with real types
// submitted: ploppable-llama; model claude-opus-5-5
