// flags: o1
#include "cGZWinTextEdit.h"

#pragma code_seg(".text$009C027E")
bool cGZWinTextEdit::Undo()
{
	if ((editFlags & kFlagAllowUndo) && !undoActions.empty())
	{
		UndoRedoAction *last = &undoActions.back();
		UndoRedoAction inv;
		if (last->inserts)
		{
			inv.removeIndex = last->insertIndex;
			inv.removeLength = last->insertText.size();
			inv.removes = true;
		}
		if (last->removes)
		{
			uint32_t pos = last->removeIndex;
			const char *p = text.data() + pos;
			inv.insertIndex = pos;
			const char *q = p + last->removeLength;
			inv.inserts = true;
			inv.insertText.assign(p, q);
		}
		inv.position = insertion;
		redoActions.push_back(inv);
		if (last->removes)
			text.erase(last->removeIndex, last->removeLength);
		if (last->inserts)
			text.insert(last->insertIndex, last->insertText);
		insertion = last->position;
		undoActions.pop_back();
		RecalculateAll();
		PutInsertionPositionInView();
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C0396")
bool cGZWinTextEdit::Redo()
{
	if ((editFlags & kFlagAllowUndo) && !redoActions.empty())
	{
		UndoRedoAction *last = &redoActions.back();
		UndoRedoAction inv;
		if (last->inserts)
		{
			inv.removeIndex = last->insertIndex;
			inv.removeLength = last->insertText.size();
			inv.removes = true;
		}
		if (last->removes)
		{
			uint32_t pos = last->removeIndex;
			const char *p = text.data() + pos;
			inv.insertIndex = pos;
			const char *q = p + last->removeLength;
			inv.inserts = true;
			inv.insertText.assign(p, q);
		}
		inv.position = insertion;
		undoActions.push_back(inv);
		if (last->removes)
			text.erase(last->removeIndex, last->removeLength);
		if (last->inserts)
			text.insert(last->insertIndex, last->insertText);
		insertion = last->position;
		redoActions.pop_back();
		RecalculateAll();
		PutInsertionPositionInView();
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg()
// submitted: noratheexplora; model claude
