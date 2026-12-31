// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZCursor.h"

#pragma code_seg(".text$009BFCEF")
void cGZWinTextEdit::SetFlags(int32_t flags)
{
	if (flags != editFlags)
	{
		int32_t changed = editFlags ^ flags;
		editFlags = flags;
		if (flags & kFlagPassword)
			editFlags = (flags & ~(kFlagWrap | kFlagHorizontalScrollBar)) | kFlagSingleLine;
		if (editFlags & kFlagSingleLine)
			editFlags &= ~(kFlagWrap | kFlagHorizontalScrollBar);
		if (editFlags & kFlagWrap)
			editFlags &= ~kFlagHorizontalScrollBar;
		if (IsInitialized())
		{
			if (changed & (kFlagEditable | kFlagCaretVisible))
			{
				if (IsVisible() && (editFlags & kFlagCaretVisible) && (editFlags & kFlagEditable))
					StartCaretTimer(true);
				else
					StartCaretTimer(false);
			}
			if (changed & (kFlagEditable | kFlagWrap | kFlagVerticalScrollBar))
			{
				RecalculateAll();
				InvalidateSelfAndParents();
				if (flags & kFlagEditable)
					SetCursor(GetCursorManager()->GetCursor(3), false);
				else
					SetCursor(0, false);
			}
		}
	}
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGZWinTextEdit/F173_te_if77.cpp
