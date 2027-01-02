// flags: o1
// cGZWinOptGrp: the least size where the buttons stay where they are.
#include "cGZWinOptGrp.h"

#pragma code_seg(".text$009C7C6C")
bool cGZWinOptGrp::get_min_max_info_manual(cRZRect &info)
{
	info.left = 0;
	info.top = 0;
	info.right = 0xFFFF;
	info.bottom = 0xFFFF;
	cGZWinChildList *list = lock_child_list_read();
	std::list<cIGZWin *>::iterator last = list->children.end();
	std::list<cIGZWin *>::iterator it = list->children.begin();
	while (it != last)
	{
		cIGZWin *window = *it;
		if (window->GetR() > info.left)
			info.left = window->GetR();
		if (window->GetB() > info.top)
			info.top = window->GetB();
		++it;
	}
	info.left += gutterX;
	info.top += gutterY;
	unlock_child_list_read(list);
	return true;
}

#pragma code_seg()
