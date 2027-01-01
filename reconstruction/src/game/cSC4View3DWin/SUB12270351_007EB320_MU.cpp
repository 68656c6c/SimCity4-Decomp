// codegen-only: the root interface has no vtable stores in this object (see gzcom.h). Plain: rel 0.212.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cGZMessage.h"
#include "cGZPersistResourceKey.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZWinMgr.h"
#include "cIGZWinProc.h"
#include "cIGZWinTextEdit.h"
#include "cSC4View3DWin.h"

void *AllocateItem_007EB320(size_t size);   // 0x005E55E0

// cSC4EstablishCityWinProc, 0x20 bytes
class cSC4EstablishCityWinProc_007EB320 : public cIGZWinProc
{
public:
	void *operator new(size_t size) { return AllocateItem_007EB320(size); }
	cSC4EstablishCityWinProc_007EB320(cIGZWinGen *window);   // 0x0076A840
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage(cIGZWin *pWin, cGZMessage &pMsg);
	virtual bool DoWinMsg(cIGZWin *pWin, uint32_t dwMessageID, uint32_t data1, uint32_t data2, uint32_t data3);
	bool Shutdown();                                      // 0x0076A4E0

	int field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14;
	int difficulty;                                       // +0x18
	cIGZWinGen *window;                                   // +0x1c
};
// cSC4CtabFilter, 0x1c bytes
class cSC4CtabFilter_007EB320 : public cIGZWinMessageFilter
{
public:
	void *operator new(size_t size) { return AllocateItem_007EB320(size); }
	cSC4CtabFilter_007EB320(cIGZWin *dialog);             // 0x0076A3C0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg);

	int field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14;
	cIGZWin *dialog;                                      // +0x18
};
class cModalWindowHost_007EB320
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void RemoveWindow(cIGZWin *window);           // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void AddWindow(cIGZWin *window, int);         // +0x28
};
// TODO(layout): only the members used here are named.
struct SC4Preferences
{
	char pad_0x000[0x6c];
	char cityName[0x200];                                 // +0x6c
	char mayorName[0x200];                                // +0x26c
	int difficulty;                                       // +0x46c
};
extern cISC4App *gApp_007EB320;             // 0x00B43C94
extern cModalWindowHost_007EB320 *gModalWindows_007EB320; // 0x00B43CE0
extern cISC4City *gCity_007EB320;                 // 0x00B43CEC
cIGZWin *CreateWindowFromScript_007EB320(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
bool SC4LimitStringLength_007EB320(cIGZString &text, uint32_t maxLength);                                   // 0x005F88D0

#pragma code_seg(".text$007EB320")
bool cSC4View3DWin::DoEstablishCityDialog()
{
	bool accepted = false;
	SC4Preferences *preferences = gApp_007EB320->GetPreferences();
	cGZPersistResourceKey key(0, 0x96a006b0, 0x2a41436b);
	cIGZWin *dialog = CreateWindowFromScript_007EB320(key, this, 0x6a414973);
	cRZAutoRefCount<cIGZWinGen> dialogGen;
	cRZAutoRefCount<cSC4EstablishCityWinProc_007EB320> winProc;
	if (dialog)
	{
		gCity_007EB320->SetDifficultyLevel(preferences->difficulty);
		dialog->PullToFront();
		dialog->GZWinMoveTo((GetW() - dialog->GetW()) / 2, (GetH() - dialog->GetH()) / 3);
		if (dialog->QueryInterface(0x5386d516, dialogGen.AsPPVoid()))
		{
			winProc = new cSC4EstablishCityWinProc_007EB320(dialogGen);
			dialogGen->SetWinProc(winProc);
		}
		cIGZWinTextEdit *textEdit;
		if (dialog->GetChildAsRecursive(0xaa4149bf, 0x231a1c57, reinterpret_cast<void **>(&textEdit)))
		{
			textEdit->SetFlag(0x800);
			cRZAutoRefCount<cIGZWinMessageFilter> filter(new cSC4CtabFilter_007EB320(dialog));
			textEdit->AsIGZWin()->AddMessageFilter(filter);
			textEdit->SetMaximumTextToAllow(0x80);
			uint32_t length = textEdit->GetTextLength();
			textEdit->SetSelection(0, length);
			SetFocusTo(textEdit->AsIGZWin());
			textEdit->Release();
		}
		if (dialog->GetChildAsRecursive(0xaa4149d2, 0x231a1c57, reinterpret_cast<void **>(&textEdit)))
		{
			if (preferences->mayorName[0])
				textEdit->SetText(cRZString(preferences->mayorName), false);
			textEdit->SetFlag(0x800);
			cRZAutoRefCount<cIGZWinMessageFilter> filter(new cSC4CtabFilter_007EB320(dialog));
			textEdit->AsIGZWin()->AddMessageFilter(filter);
			textEdit->SetMaximumTextToAllow(0x80);
			textEdit->Release();
			cGZMessage message;
			message.data2 = 0;
			message.data3 = 0;
			message.type = 0x9b1552d8;
			message.data1 = reinterpret_cast<uint32_t>(textEdit);
			dialogGen->AsIGZWin()->DoMessage(message);
		}
		gModalWindows_007EB320->AddWindow(dialog, 1);
		int result = winMgr->DoModalWin(dialog);
		gModalWindows_007EB320->RemoveWindow(dialog);
		accepted = result == 0;
		if (accepted)
		{
			cRZString name;
			int difficulty = winProc->difficulty;
			gCity_007EB320->SetDifficultyLevel(difficulty);
			preferences->difficulty = difficulty;
			cIGZWinTextEdit *nameEdit;
			if (dialog->GetChildAsRecursive(0xaa4149bf, 0x231a1c57, reinterpret_cast<void **>(&nameEdit)))
			{
				nameEdit->GetText(name);
				SC4LimitStringLength_007EB320(name, 0x1ff);
				strcpy(preferences->cityName, name.c_str());
				gCity_007EB320->SetCityName(name);
				gCity_007EB320->SetCityNameChanged(true);
				nameEdit->Release();
			}
			if (dialog->GetChildAsRecursive(0xaa4149d2, 0x231a1c57, reinterpret_cast<void **>(&nameEdit)))
			{
				nameEdit->GetText(name);
				SC4LimitStringLength_007EB320(name, 0x1ff);
				strcpy(preferences->mayorName, name.c_str());
				gCity_007EB320->SetMayorName(name);
				nameEdit->Release();
			}
			cRZAutoRefCount<cISC4App> app(gApp_007EB320);
			app->SavePreferences();
			gCity_007EB320->SetEstablished(true);
		}
		winProc->Shutdown();
		winMgr->DestroyWindow(dialog);
		SetFocus();
		dialog->Release();
	}
	return accepted;
}
#pragma code_seg()
