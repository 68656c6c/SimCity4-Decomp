#ifndef SC4_CWINLISTW_H
#define SC4_CWINLISTW_H
// The name is ours.

#include "cIGZWin.h"

// (a list of windows as the manager keeps them: a circular chain with a sentinel,
// each node holds next, previous and the window)
struct cWinListW
{
	struct Node
	{
		Node *next;
		Node *prev;
		cIGZWin *win;
	};
	Node *head;
	bool Empty() const { return head->next == head; }
	cIGZWin *Front() const { return head->next->win; }
	void Clear();       // 0x0050A2A0
	void PopFront();    // 0x00427470
	void PushBack(cIGZWin *const &w);   // 0x0099D291
};

#endif
