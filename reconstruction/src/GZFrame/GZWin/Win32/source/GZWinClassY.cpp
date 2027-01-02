// flags: o1
// The base of the dialog windows; class in cGZWinDlg.h.
#include "gzcom.h"
#include "cGZWinDlg.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009DA629")
bool cGZWinDlg::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xC12E57E2)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinDlg *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009DA656")
cGZWinDlg::~cGZWinDlg()
{
	cGZWin::Shutdown();
}

#pragma code_seg(".text$009DA676")
bool cGZWinDlg::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	bool result = false;
	cIGZWin *child = IsChildKeyEquivalent(key, modifiers);
	if (child)
	{
		GetWindowManager()->GZSetFocus(child);
		result = SendMsg(child, 5, key, modifiers, 0);
	}
	return result;
}

#pragma code_seg(".text$009DA6C5")
void cGZWinDlg::Post(uint32_t data)
{
	GetWindowManager()->GZWinMsgPost(0xF, (uint32_t)(cGZWin *)this, data);
}

#pragma code_seg(".text$009CDB5A")
cGZWinDlg::cGZWinDlg()
{
}
#pragma code_seg()
