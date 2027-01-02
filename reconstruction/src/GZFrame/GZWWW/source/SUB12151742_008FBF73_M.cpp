// flags: o1
// cGZWinHTML::SetDocument: the override of cIGZWinHTML slot 22; it runs with `this` adjusted to that base at +0xD8.
#include "cGZWinHTML.h"

// (a window message built in place)
struct cHTMLWindowMessage : public cGZMessage
{
	__forceinline cHTMLWindowMessage(uint32_t msgType, uint32_t d1, uint32_t d2, uint32_t d3)
	{
		type = msgType;
		data1 = d1;
		data2 = d2;
		data3 = d3;
	}
};

#pragma code_seg(".text$008FBF73")
bool cGZWinHTML::SetDocument(const std::string &text, const cRZString &baseURL)
{
	if (InternalSetDocument(text, baseURL))
	{
		int32_t oldState = documentState;
		if (oldState != kLoaded)
		{
			documentState = kLoaded;
			cHTMLWindowMessage msg(kMessageStateChanged, (uint32_t)static_cast<cIGZWin *>(this), 2, oldState);
			SendMsg(notificationTarget, msg);
		}
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}
#pragma code_seg()
