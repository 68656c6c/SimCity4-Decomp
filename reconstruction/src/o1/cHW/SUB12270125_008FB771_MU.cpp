// flags: o1
// cGZWinHTML::DoLinkJump: tells the notification target that a link was used, and follows it.
#include "cGZWinHTML.h"

// (a window message built in place)
struct cHTMLWindowMessage : public cGZMessage
{
	cHTMLWindowMessage(uint32_t msgType, uint32_t d1, uint32_t d2, uint32_t d3)
	{
		type = msgType;
		data1 = d1;
		data2 = d2;
		data3 = d3;
	}
};

#pragma code_seg(".text$008FB771")
bool cGZWinHTML::DoLinkJump(const cIGZString &url)
{
	cRZAutoRefCount<cIGZString> link(new cRZString(url));
	cHTMLWindowMessage msg(kMessageLinkJump, (uint32_t)static_cast<cIGZWin *>(this), (uint32_t)(cIGZString *)link, 0);
	bool handled = SendMsg(notificationTarget, msg);
	if (handled && (htmlFlags & kFollowLinks))
		SetURL(static_cast<const cRZString &>(*link), false);
	return handled;
}
#pragma code_seg()
