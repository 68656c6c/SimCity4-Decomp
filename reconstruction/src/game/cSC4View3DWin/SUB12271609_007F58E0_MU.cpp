// cSC4View3DWin::DoMessage, slot 3 of the window filter base at +8. The game's command handler
// 0x007EC2D0 contains the same button code, menu switch and main menu test.
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinBtn.h"
#include "cISC4City.h"
#include "cISC4View3DWin.h"
#include "cSC4View3DWin.h"

namespace nsSC4TutorialSystem { bool FilterUICommandMessage(cGZMessage &message); }   // 0x0043F530

namespace nsGZWinUtils { bool SetButtonToggleState(cIGZWin *window, uint32_t id, bool pressed); }   // 0x009AFE69

extern cISC4City *DAT_00b43cec_007F58E0;

class cSC4MainMenuWinProc_007F58E0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14();
};
// `shown`: the button of `menu` is down now. The main menu test at the end runs in each of the three cases; the binary holds one copy
// (0x007F5C6F). 0x007EC2D0 has one test behind its shared code.
// codegen-only: forceinline. The binary has this code expanded in all three cases; as a plain function it stays a call (rel 0.505).
__forceinline void SwitchMenu_007F58E0(cSC4View3DWin *view, bool shown, int menu)
{
	if (shown)
	{
		if (view->openPanel != -1)
		{
			uint32_t button = (uint32_t)-1;
			view->HidePanel(view->openPanel);
			switch (view->openPanel)
			{
			case 0:
			case 4: button = 0x2988bc85; break;
			case 1: button = 0xc988bc79; break;
			case 2: button = 0x4988bc6a; break;
			case 3: button = 0x8988bc94; break;
			}
			nsGZWinUtils::SetButtonToggleState(view->mainWindow, button, false);
		}
		view->openPanel = menu;
		view->ShowPanel(menu);
	}
	else if (view->openPanel == menu)
	{
		view->openPanel = -1;
		view->HidePanel(menu);
	}
	if (view->flag_0x2D5 || view->flag_0x2D4 || view->flag_0x2D6)
		static_cast<cSC4MainMenuWinProc_007F58E0 *>(static_cast<void *>(view->mainMenuWinProc))->vfn_0x14();
}

#pragma code_seg(".text$007F58E0")
bool cSC4View3DWin::DoMessage(cIGZWin *window, cGZMessage &message)
{
	if (!nsSC4TutorialSystem::FilterUICommandMessage(message))
		return true;
	if (!window->GetFlag(0x1000))
	{
		if (message.type == 0x12)
			return true;
		if (message.type == 3)
		{
			if (message.data1 == 0x287259f6)
			{
				HandleButtonActivated(window, message);
				return true;
			}
			if (message.data1 == 0x287259f7)
			{
				// `view`: the binary converts `this` to the start of the class at the top of each
				// case; members called through `this` convert it only at the first virtual call.
				switch (message.data2)
				{
				case 0x4988bc6a:
				{
					cSC4View3DWin *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0x4988bc6a, 0x8810, reinterpret_cast<void **>(&button.p)))
							shown = button->GetBtnFlag(1);
					}
					view->CloseSecondaryMenu();
					SwitchMenu_007F58E0(view, shown, 2);
					break;
				}
				case 0x2988bc85:
					DoPanelCommandGUI(0x6a935c34);
					break;
				case 0x8988bc94:
				{
					cSC4View3DWin *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0x8988bc94, 0x8810, button.AsPPVoid()))
							shown = button->GetBtnFlag(1);
					}
					view->CloseSecondaryMenu();
					SwitchMenu_007F58E0(view, shown, 3);
					break;
				}
				case 0xc988bc79:
				{
					cSC4View3DWin *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0xc988bc79, 0x8810, reinterpret_cast<void **>(&button.p)))
						{
							shown = button->GetBtnFlag(1);
							if (shown && !DAT_00b43cec_007F58E0->GetEstablished() && !view->DoEstablishCityDialog())
							{
								button->SetBtnFlag(1, false);
								break;
							}
						}
					}
					view->CloseSecondaryMenu();
					SwitchMenu_007F58E0(view, shown, 1);
					break;
				}
				}
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
