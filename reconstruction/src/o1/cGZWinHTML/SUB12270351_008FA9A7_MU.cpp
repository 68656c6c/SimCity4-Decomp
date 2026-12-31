// flags: o1
// cGZWinHTML::CancelCurrentLoadRequest: the override of cIGZWinHTML slot 24; it runs with `this` adjusted to that base at +0xD8.
#include "cGZWinHTML.h"

#pragma code_seg(".text$008FA9A7")
bool cGZWinHTML::CancelCurrentLoadRequest()
{
	if (documentState == kLoading)
	{
		documentState = kNotLoaded;
		cGZMessage msg;
		msg.type = kMessageStateChanged;
		msg.data2 = 0;
		msg.data3 = 1;
		msg.data1 = reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this));
		SendMsg(notificationTarget, msg);
		return false;
	}
	return true;
}
#pragma code_seg()
