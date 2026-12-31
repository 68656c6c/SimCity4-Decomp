#include <string.h>
#include <string>
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cIGZWinGen.h"
#include "cISC4Simulator.h"
#include "cISC4App.h"
#include "cIGZWin.h"

struct cGZWinMessage_00444160
{
	uint32_t type;
	uint32_t subType;
	uint32_t data;
};

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                         // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160();
	virtual void SetType(uint32_t type);   // +0x14
	virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160(); virtual void vfn_0x24(); virtual void vfn_0x28_00444160();
	virtual void SetData1(uint32_t data);   // +0x2C
private:
	char pad_0x04[0x2C - 4];
};
extern cIGZMessageServer2 *gMessageServer2_00444160;   // 0x00B43CCC
extern cISC4Simulator *gService_00B43D5C_00444160;
extern cISC4App *gSC4App_00444160;   // 0x00B43C94

class cISC4HTMLText_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160();
	virtual void vfn_0x3C_00444160(); virtual void vfn_0x40(); virtual void vfn_0x44_00444160(); virtual void vfn_0x48_00444160(); virtual void vfn_0x4C_00444160(); virtual void vfn_0x50_00444160();
	virtual void vfn_0x54_00444160(); virtual void vfn_0x58_00444160(); virtual void vfn_0x5C_00444160(); virtual void vfn_0x60_00444160();
	virtual void SetText(cRZString *text);   // +0x64
};
class cIGZWinMgr : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual bool GZWinMsgPost(uint32_t type, cIGZWin *window, uint32_t data);   // +0x24
};


// handles the sc4:// links of the tutorial texts
class cSC4HTMLLinkHandler_00444160
{
public:
	cSC4HTMLLinkHandler_00444160() : mFlag_00444160(false) {}
	bool HandleLink(cIGZString *link, uint32_t flags);   // 0x0078D140
private:
	bool mFlag_00444160;
};

class cIGZWinProc_00444160 { public: virtual bool DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message) = 0; };
class cSC4TutorialTask_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160();
	virtual void vfn_0x3C_00444160();
	virtual void vfn_0x40();   // +0x40
};
class cSC4TutorialUIWinProcBase_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual cSC4TutorialTask_00444160 *GetCurrentTask_00444160();   // +0x24
};
class cSC4TutorialUIWinProcRoot_00444160 : public cSC4TutorialUIWinProcBase_00444160 { protected: uint32_t mRefCount; };
class cSC4TutorialUIWinProc_00444160 : public cSC4TutorialUIWinProcRoot_00444160, public cIGZWinProc_00444160
{
public:
	virtual bool DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message);
	void MoveToNextTask_00444160();              // 0x00443BD0
	void RestartTutorial_00444160(bool pause);   // 0x00441E50
	void ShowExitDialog_00444160();              // 0x00441EE0
private:
	char pad_0x0C[4];
	cRZAutoRefCount<cIGZWinGen> mpWindow;      // +0x10
	cRZAutoRefCount<cISC4HTMLText_00444160> mpTextWindow;  // +0x14
	char pad_0x18[0x24 - 0x18];
	cRZAutoRefCount<cIGZWin> mpExitDialog;  // +0x24
	char pad_0x28[0x3B - 0x28];
	bool mFlag_0x3B;                    // +0x3B
};

#pragma code_seg(".text$00444160")
bool cSC4TutorialUIWinProc_00444160::DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message)
{
	if (window == mpWindow->AsIGZWin())
	{
		cIGZString *link;
		switch (message->type)
		{
		case 0xE4A85D91:   // a link was clicked
			link = reinterpret_cast<cIGZString *>(message->data);
			if (link && link->IsEqual(&cRZString("sc4://action/next_tutorial"), false))
			{
				MoveToNextTask_00444160();
				return false;
			}
			return !cSC4HTMLLinkHandler_00444160().HandleLink(link, 0);
		case 0xA2BF8AD5:
			if (mpWindow)
			{
				cIGZWin *mainWindow = mpWindow->AsIGZWin();
				if (mainWindow)
				{
					mainWindow->AddRef();
					{
						cRZAutoRefCount<cIGZWin> child(mainWindow->GetChildWindowFromIDRecursive(0x4A383DA6));
						if (child)
							child->SetNotificationTarget(mainWindow);
					}
					mainWindow->Release();
					return false;
				}
			}
			break;
		case 3:   // command
		{
			cSC4TutorialTask_00444160 *task = GetCurrentTask_00444160();
			if (task)
			{
				task->AddRef();
				if (message->subType == 0x287259F6)   // button click
				{
					if (message->data != 0x4A383DA6)
					{
						if (message->data > 0x6AAEEC40 && message->data <= 0x6AAEEC43)
						{
							// a button of the exit dialog
							mpExitDialog->GetWindowManager()->GZWinMsgPost(15, mpExitDialog, 1);
							mpExitDialog->HideWindow();
							if (message->data == 0x6AAEEC41)
							{
								task->vfn_0x40();
								cRZAutoRefCount<cIGZMessage2> notification_00444160(new cIGZMessage2);
								notification_00444160->SetType(0xAA3840E6);
								notification_00444160->SetData1(!mFlag_0x3B);
								gMessageServer2_00444160->MessageSend(notification_00444160);
								gService_00B43D5C_00444160->Pause();
								gSC4App_00444160->RequestGoToRegionView(0);
							}
							else if (message->data == 0x6AAEEC42)
								RestartTutorial_00444160(mFlag_0x3B);
						}
						else
						{
							cIGZWin *mainWindow = mpWindow->AsIGZWin();
							uint32_t id = message->data;
							cIGZWin *button = mainWindow->GetChildWindowFromIDRecursive(id);
							if (button && mpTextWindow)
							{
								cIGZVariant *linkText = 0;
								if (button->GetParam(0x0A8FE6CB, &linkText))
								{
									cRZString text;
									if (linkText->GetValString(text))
										mpTextWindow->SetText(&text);
									linkText->Release();
								}
							}
						}
					}
					else
						ShowExitDialog_00444160();
					task->Release();
					return true;
				}
				task->Release();
			}
			break;
		}
		}
	}
	return false;
}
#pragma code_seg()
