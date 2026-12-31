#ifndef SC4_CIGZWINMESSAGETARGET_H
#define SC4_CIGZWINMESSAGETARGET_H

#include "gzcom.h"

struct cGZMessage;
class cIGZWin;

class cIGZWinMessageTarget : public cIGZUnknown
{
public:
	virtual bool DoWinMessage(cIGZWin *window, cGZMessage &message) = 0;                     // +0x0c
	virtual bool DoWinMsg(cIGZWin *window, uint32_t type, void *data1, uint32_t data2, uint32_t data3) = 0;   // +0x10
};

#endif
