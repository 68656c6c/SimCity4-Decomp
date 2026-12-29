#ifndef SC4_CIGZWINMESSAGEFILTER_H
#define SC4_CIGZWINMESSAGEFILTER_H
// cIGZWinMessageFilter (IID 0xC6AE7085): sees the messages of a window before the window does. Names: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
#include "gzcom.h"

class cIGZWin;
struct cGZMessage;

class cIGZWinMessageFilter : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg) = 0;   // slot 3
};

#endif
