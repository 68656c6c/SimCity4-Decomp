// flags: o1
#include "cGZWinTextEdit.h"
#include <algorithm>

#pragma code_seg(".text$009C07E1")
bool cGZWinTextEdit::InsertTextHighLevel(const cRZString &added)
{
	if ((editFlags & kFlagSingleLine) && *added.data() == '\n')
	{
		insertion.selectionStart = insertion.selectionEnd = insertion.index;
		InvalidateSelfAndParents();
	}
	else
	{
		cRZString tmp;
		InsertionPosition saved = insertion;
		uint32_t start = insertion.index;
		if (insertion.selectionStart != insertion.selectionEnd)
		{
			uint32_t lo = std::min(insertion.selectionStart, insertion.selectionEnd);
			uint32_t len = std::max(insertion.selectionStart, insertion.selectionEnd) - lo;
			cIGZWinTextEdit *edit = this;
			edit->RemoveText(lo, len, &tmp);
			edit->SetInsertionIndex(lo);
			start = lo;
			insertion.selectionStart = insertion.selectionEnd = insertion.index;
		}
		if ((editFlags & kFlagOverwrite) && tmp.empty() && insertion.index < text.size())
			static_cast<cIGZWinTextEdit *>(this)->RemoveChar(insertion.index, false, &tmp);
		cIGZWinTextEdit *edit = this;
		uint32_t inserted = edit->InsertText(const_cast<char *>(added.data()), added.size(), insertion.index);
		if (inserted)
			AddUndoRecordForTextInsertion(saved, start, text.data() + insertion.index, inserted, tmp.data(), tmp.size());
		else
			PlaySoundA(1);
		preferredX = -1;
		insertion.selectionStart = insertion.selectionEnd = insertion.index;
		PutInsertionPositionInView();
		if (editFlags & kFlagNotifyOnChange)
			SendMsg(notificationTarget, 0x9b1552d8, (uint32_t)edit, 0, 0);
	}
	return true;
}

#pragma code_seg()
// submitted: noratheexplora
