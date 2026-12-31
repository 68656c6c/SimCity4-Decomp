#ifndef SC4_CMSGTARGETINFOW_H
#define SC4_CMSGTARGETINFOW_H
// The name is ours; the original is probably cGZWinMgrBase::MessageTargetInfo (the Mac pair of 0x009DBADD, the constructor of the list of them).

#include "cGZMessage.h"
#include "cIGZWin.h"

// (a pending message with its target window; the list that holds them is the game's own)
struct cMsgTargetInfoW
{
	cMsgTargetInfoW()
	{
		win = 0;
		msg.type = 0;
		msg.data1 = 0;
		msg.data2 = 0;
		msg.data3 = 0;
	}
	cMsgTargetInfoW(cIGZWin *w, const cGZMessage &m);   // 0x009DB1A1
	cMsgTargetInfoW &operator=(const cMsgTargetInfoW &o);   // 0x009DB646
	cIGZWin *win;
	cGZMessage msg;
};

#endif
