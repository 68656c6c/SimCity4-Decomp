// flags: o1
// cGZWinHTML_008FA9A7::CancelCurrentLoadRequest (class tables): the cIGZWinHTML_008FA9A7 override (slot 24) of the HTML window.
// It runs with `this` adjusted to the cIGZWinHTML_008FA9A7 subobject at +0xD8.
#include "models/GZWinCore.h"

// (only the slots below are known)
class cIGZWinHTML_008FA9A7 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_008FA9A7(); virtual void vfn_0x10_008FA9A7(); virtual void vfn_0x14_008FA9A7(); virtual void vfn_0x18_008FA9A7();
	virtual void vfn_0x1c_008FA9A7(); virtual void vfn_0x20_008FA9A7(); virtual void vfn_0x24_008FA9A7(); virtual void vfn_0x28_008FA9A7();
	virtual void vfn_0x2c_008FA9A7(); virtual void vfn_0x30_008FA9A7(); virtual void vfn_0x34_008FA9A7(); virtual void vfn_0x38_008FA9A7();
	virtual void vfn_0x3c_008FA9A7(); virtual void vfn_0x40_008FA9A7(); virtual void vfn_0x44_008FA9A7();
	virtual void LoadURL_008FA9A7(const cIGZString &url, bool reload);                         // +0x48
	virtual void vfn_0x4c_008FA9A7(); virtual void vfn_0x50_008FA9A7(); virtual void vfn_0x54_008FA9A7();
	virtual bool SetDocument_008FA9A7(const std::string &text, const cRZString &baseURL);       // +0x58
	virtual void vfn_0x5c_008FA9A7();
	virtual bool CancelCurrentLoadRequest();                                           // +0x60
	virtual bool DoLinkJump_008FA9A7(const cIGZString &url);                                    // +0x64
};

class cGZWinHTML_008FA9A7 : public cGZWin, public cIGZWinHTML_008FA9A7
{
public:
	virtual bool CancelCurrentLoadRequest();

	char pad_0xdc[0x180 - 0xdc];
	uint32_t style;          // +0x180
	char pad_0x184[0x464 - 0x184];
	int32_t documentState;   // +0x464
};

enum { kGZMSG_HTMLDocumentStateChanged = 0xE4A85D8F };

#pragma code_seg(".text$008FA9A7")
bool cGZWinHTML_008FA9A7::CancelCurrentLoadRequest()
{
	if (documentState == 1)
	{
		documentState = 0;
		cGZMessage msg;
		msg.type = kGZMSG_HTMLDocumentStateChanged;
		msg.data2 = 0;
		msg.data3 = 1;
		msg.data1 = reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this));
		SendMsg(notificationTarget, msg);
		return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
