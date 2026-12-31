// nSC4UI::GenericNotificationDialog: shows a dialog with a title and a message and waits until it is closed (0x0078DD80).
// See nSC4UI::GenericConfirmationDialog, 0x0078DFF0.
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cIGZFramework.h"
#include "cIGZString.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"
#include "cIGZWinProc.h"
#include "cIGZWinText.h"
#include "cRZAutoRefCount.h"

class cModalWindowHost
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void Pop(cIGZWin *window);   // 0x18
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void Push(cIGZWin *window, int flag);   // 0x28
};
extern cModalWindowHost *DAT_00b43ce0;
cIGZWinMgr *RZGetWindowManager();   // 0x00913C46
cIGZFramework *RZGetFramework();    // 0x008793EC
bool SC4GetPopupModalDialogsEnabled();   // 0x005F9090
cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390

class cIGZWinMgrPtr
{
public:
	cIGZWinMgrPtr() : p(0)
	{
		if (cIGZFramework *framework = RZGetFramework())
			framework->GetSystemService(0xa417445e, 0x5a4, (void **)&p);
	}
	~cIGZWinMgrPtr();   // 0x004177F0
	cIGZWinMgr *operator->() const { return p; }

private:
	cIGZWinMgr *p;
};

class cSC4AutoGamePause
{
public:
	cSC4AutoGamePause(bool pause, bool hideUI, bool lockInput, bool restore);   // 0x005F9320
	~cSC4AutoGamePause();                                                       // 0x005F9360

	bool state[4];
};

// Ends the modal state when a button of the dialog is pressed (0x0078DCE0); vtable 0x00AB55C0.
class cSC4GenericDialogWinProc : public cIGZWinProc
{
public:
	cSC4GenericDialogWinProc() : refCount(0) {}
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage(cIGZWin *window, cGZMessage &message);
	virtual bool DoWinMsg(cIGZWin *window, uint32_t message, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual ~cSC4GenericDialogWinProc() {}

private:
	uint32_t refCount;
};

#pragma code_seg(".text$0078DD80")
void GenericNotificationDialog_0078DD80(const cIGZString &title, const cIGZString &message)
{
	const uint32_t kDialogKey = 0xca8cbf0f;
	const uint32_t kDialogID = 0xaa8def97;
	const uint32_t kTitleID = 0xca8cc4b6;
	const uint32_t kMessageID = 0x4a8cc4a9;

	if (SC4GetPopupModalDialogsEnabled())
	{
		cIGZWinMgr *windowManager = RZGetWindowManager();
		cIGZWin *parent = cIGZWinMgrPtr()->GetMainWindow();
		cIGZWin *previousModal = windowManager->GZGetFocus();
		cGZPersistResourceKey key(0, 0x96a006b0, kDialogKey);
		cIGZWin *dialog = SC4CreateWindowFromScript(key, parent, kDialogID);
		cRZAutoRefCount<cIGZWinGen> dialogControl;
		cRZAutoRefCount<cIGZWinProc> winProc;
		if (dialog)
		{
			cSC4AutoGamePause pause(false, false, true, true);
			dialog->PullToFront();
			dialog->GZWinMoveTo((parent->GetW() - dialog->GetW()) / 2, (parent->GetH() - dialog->GetH()) / 3);
			if (dialog->QueryInterface(0x5386d516, dialogControl.AsPPVoid()))
			{
				winProc = new cSC4GenericDialogWinProc;
				dialogControl->SetWinProc(winProc);
			}

			cIGZWinText *text;
			if (dialog->GetChildAsRecursive(kTitleID, 0x212cdc1f, (void **)&text))
			{
				text->SetCaption(title);
				text->Release();
			}
			if (dialog->GetChildAsRecursive(kMessageID, 0x212cdc1f, (void **)&text))
			{
				text->SetCaption(message);
				text->Release();
			}
			DAT_00b43ce0->Push(dialog, 1);
			windowManager->DoModalWin(dialog);
			DAT_00b43ce0->Pop(dialog);
			dialogControl->SetWinProc(0);
			winProc = 0;
			windowManager->DestroyWindow(dialog);
			if (windowManager->IsWindowValid(previousModal))
				windowManager->GZSetFocus(previousModal);
			dialog->Release();
		}
	}
}
#pragma code_seg()
