#include "cIGZWinBtn.h"
#include "cISC4City.h"
#include "cSC4View3DWin.h"

class cIGZKeyboard
{
public:
    virtual void vfn_0x00();
    virtual bool IsKeyDown(int key);                 // +0x08
    virtual bool IsKeyDown(int key, uint32_t);       // +0x04
    virtual bool IsKeyDownNow(int key);              // +0x0c
};
__forceinline bool IsKeyHeld_007EC2D0(cIGZKeyboard *keyboard, int key) { return keyboard->IsKeyDownNow(key); }
class cSC4MainMenuWinProc_007EC2D0
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14();                         // +0x14
};
extern cISC4City *gCity_007EC2D0;                    // 0x00B43CEC
namespace nsGZWinUtils { bool SetButtonToggleState(cIGZWin *window, uint32_t id, bool pressed); }   // 0x009AFE69

#pragma code_seg(".text$007EC2D0")
void cSC4View3DWin::DoPanelCommandGUI(uint32_t command)
{
    switch (command)
    {
        case 0x6a935c34:
        case 0x6a935ca4:
        case 0x6a935ca8:
        case 0x6a935cab:
        {
            bool shown = false;
            int panel = -1;
            if (command == 0x6a935c34)
            {
                cRZAutoRefCount<cIGZWinBtn> button;
                panel = 0;
                if (mainWindow->GetChildAsRecursive(0x2988bc85, 0x8810, reinterpret_cast<void **>(&button.p)))
                {
                    shown = button->GetBtnFlag(1);
                }
                bool all = IsKeyHeld_007EC2D0(keyboard, 0x10) && IsKeyHeld_007EC2D0(keyboard, 0x11) && IsKeyHeld_007EC2D0(keyboard, 0x12);
                if (!flag_0x125 || !all)
                {
                    panel = gCity_007EC2D0->GetEstablished() ? 4 : 0;
                }
            }
            else
            {
                if (command == 0x6a935ca4)
                {
                    cRZAutoRefCount<cIGZWinBtn> button;
                    if (mainWindow->GetChildAsRecursive(0xc988bc79, 0x8810, reinterpret_cast<void **>(&button.p)))
                    {
                        shown = button->GetBtnFlag(1);
                        if (shown && !gCity_007EC2D0->GetEstablished() && !DoEstablishCityDialog())
                        {
                            button->SetBtnFlag(1, false);
                            return;
                        }
                    }
                    panel = 1;
                }
                else
                {
                    if (command == 0x6a935ca8)
                    {
                        cRZAutoRefCount<cIGZWinBtn> button;
                        if (mainWindow->GetChildAsRecursive(0x4988bc6a, 0x8810, reinterpret_cast<void **>(&button.p)))
                        {
                            shown = button->GetBtnFlag(1);
                        }
                        panel = 2;
                    }
                    else
                    {
                        if (command == 0x6a935cab)
                        {
                            cRZAutoRefCount<cIGZWinBtn> button;
                            if (mainWindow->GetChildAsRecursive(0x8988bc94, 0x8810, button.AsPPVoid()))
                            {
                                shown = button->GetBtnFlag(1);
                            }
                            panel = 3;
                        }
                    }
                }
            }
            CloseSecondaryMenu();
            if (shown)
            {
                int id = -1;
                if (openPanel != -1)
                {
                    HidePanel(openPanel);
                    switch (openPanel)
                    {
                        case 0:
                        case 4:
                        id = 0x2988bc85;
                        break;
                        case 1:
                        id = 0xc988bc79;
                        break;
                        case 2:
                        id = 0x4988bc6a;
                        break;
                        case 3:
                        id = 0x8988bc94;
                        break;
                    }
                    nsGZWinUtils::SetButtonToggleState(mainWindow, id, false);
                }
                openPanel = panel;
                ShowPanel(panel);
            }
            else
            {
                if (panel == openPanel)
                {
                    openPanel = -1;
                    HidePanel(panel);
                }
            }
            if (flag_0x2D5 || flag_0x2D4 || flag_0x2D6)
            {
                static_cast<cSC4MainMenuWinProc_007EC2D0 *>(static_cast<void *>(mainMenuWinProc))->vfn_0x14();
            }
            break;
        }
    }
}
#pragma code_seg()
