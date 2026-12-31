// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CF8C7")
bool cGZWinCombo::SetSelection(int32_t index, bool notify)
{
	do {
	if (index < 0) break;
	if (index >= stringCount) break;
	selection = index;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
	{
		std::list<cRZString>::iterator it = strings.begin();
		int32_t n = index;
		while (n > 0)
		{
			++it;
			n--;
		}
		cRZString tmp(*it);
		tmp.Trim();
		edit->SetText(tmp.data(), tmp.size(), 0);
	}
	InvalidateSelfAndParents();
	if (notify)
		send_combo_changed_msg();
	return true;
	} while (0);
	return false;
}

#pragma code_seg()
