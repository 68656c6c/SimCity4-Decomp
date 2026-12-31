// flags: o1
// cGZWinCombo: selects a string and shows it in the text field, without blanks and tabs at its ends.
#include "cGZWinCombo.h"
#include "cIGZWinTextEdit.h"

#pragma code_seg(".text$009CF8C7")
bool cGZWinCombo::SetSelection(int32_t index, bool sendChangedNotification)
{
	if (index < 0)
		return false;
	if (index >= stringCount)
		return false;
	selection = index;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
	{
		std::list<cRZString>::iterator it = strings.begin();
		int32_t remaining = index;
		while (remaining > 0)
		{
			++it;
			remaining--;
		}
		cRZString text(*it);
		text.Trim();
		edit->SetText(const_cast<char *>(text.data()), text.size(), false);
	}
	InvalidateSelfAndParents();
	if (sendChangedNotification)
		send_combo_changed_msg();
	return true;
}

#pragma code_seg()
