#include "cRZAutoRefCount.h"
class cIGZWin
{
public:
    virtual bool QueryInterface(unsigned int riid, void **object);    // +0x0
    virtual unsigned int AddRef();    // +0x4
    virtual unsigned int Release();    // +0x8
    virtual void vfn_0xc_007ABDF0(); virtual void vfn_0x10_007ABDF0(); virtual void vfn_0x14_007ABDF0(); virtual void vfn_0x18_007ABDF0(); virtual void vfn_0x1c_007ABDF0(); virtual void vfn_0x20_007ABDF0();
    virtual void vfn_0x24_007ABDF0(); virtual void vfn_0x28_007ABDF0(); virtual void vfn_0x2c_007ABDF0(); virtual void vfn_0x30_007ABDF0(); virtual void vfn_0x34_007ABDF0(); virtual void vfn_0x38_007ABDF0();
    virtual void vfn_0x3c_007ABDF0(); virtual void vfn_0x40_007ABDF0(); virtual void vfn_0x44_007ABDF0(); virtual void vfn_0x48_007ABDF0(); virtual void vfn_0x4c_007ABDF0(); virtual void vfn_0x50_007ABDF0();
    virtual void vfn_0x54_007ABDF0(); virtual void vfn_0x58_007ABDF0(); virtual void vfn_0x5c_007ABDF0(); virtual void vfn_0x60_007ABDF0(); virtual void vfn_0x64_007ABDF0(); virtual void vfn_0x68_007ABDF0();
    virtual void vfn_0x6c_007ABDF0(); virtual void vfn_0x70_007ABDF0(); virtual void vfn_0x74_007ABDF0();
    virtual bool MoveRelativeTo(cIGZWin *other, int order);    // +0x78
    virtual void vfn_0x7c_007ABDF0(); virtual void vfn_0x80_007ABDF0(); virtual void vfn_0x84_007ABDF0();
    virtual cIGZWin *GetChildWindowFromID(unsigned int id);    // +0x88
    virtual void vfn_0x8c_007ABDF0(); virtual void vfn_0x90_007ABDF0();
    virtual bool GetChildAsRecursive(unsigned int id, unsigned int riid, void **object);    // +0x94
    virtual void vfn_0x98_007ABDF0(); virtual void vfn_0x9c_007ABDF0(); virtual void vfn_0xa0_007ABDF0(); virtual void vfn_0xa4_007ABDF0(); virtual void vfn_0xa8_007ABDF0(); virtual void vfn_0xac_007ABDF0();
    virtual void vfn_0xb0_007ABDF0(); virtual void vfn_0xb4_007ABDF0(); virtual void vfn_0xb8_007ABDF0(); virtual void vfn_0xbc_007ABDF0(); virtual void vfn_0xc0_007ABDF0(); virtual void vfn_0xc4_007ABDF0();
    virtual void vfn_0xc8_007ABDF0(); virtual void vfn_0xcc_007ABDF0(); virtual void vfn_0xd0_007ABDF0(); virtual void vfn_0xd4_007ABDF0(); virtual void vfn_0xd8_007ABDF0(); virtual void vfn_0xdc_007ABDF0();
    virtual void vfn_0xe0_007ABDF0(); virtual void vfn_0xe4_007ABDF0(); virtual void vfn_0xe8_007ABDF0(); virtual void vfn_0xec_007ABDF0(); virtual void vfn_0xf0_007ABDF0(); virtual void vfn_0xf4_007ABDF0();
    virtual void vfn_0xf8_007ABDF0(); virtual void vfn_0xfc_007ABDF0(); virtual void vfn_0x100_007ABDF0(); virtual void vfn_0x104_007ABDF0(); virtual void vfn_0x108_007ABDF0(); virtual void vfn_0x10c_007ABDF0();
    virtual unsigned int SetFlag(unsigned int flag, bool on);    // +0x110
    virtual bool ShowWindow();    // +0x114
    virtual bool HideWindow();    // +0x118
    virtual bool IsVisible();    // +0x11c
};
class cIGZWinBtn_007ABDF0
{
public:
    virtual bool QueryInterface(unsigned int riid, void **object);    // +0x0
    virtual unsigned int AddRef();    // +0x4
    virtual unsigned int Release();    // +0x8
    virtual void vfn_0xc_007ABDF0(); virtual void vfn_0x10_007ABDF0(); virtual void vfn_0x14_007ABDF0(); virtual void vfn_0x18_007ABDF0(); virtual void vfn_0x1c_007ABDF0(); virtual void vfn_0x20_007ABDF0();
    virtual void SetChecked(bool toggled);    // +0x24   // name inferred
};
extern const unsigned int gTabToggleIDs_007ABDF0[3];   // 0xAB91AC
const unsigned int kIID_cIGZWinBtn = 0x8810;
class cSC4WinRegionScreen_007ABDF0 : public cIGZWin
{
public:
    void ShowTab(int tab);

    char pad_0x004[0xe8];
    cRZAutoRefCount<cIGZWin> tabButtons[3];   // +0xec
    cRZAutoRefCount<cIGZWin> tabPanels[3];    // +0xf8
};
#pragma code_seg(".text$007ABDF0")
// Shows one tab, or hides it when it is already visible.
void cSC4WinRegionScreen_007ABDF0::ShowTab(int tab)
{
    int selected = -1;
    cIGZWin *bar = GetChildWindowFromID(0x09ebe9ee);
    if (tab >= 0 && tabButtons[tab] && tabButtons[tab]->IsVisible())
    {
        if (tabButtons[tab])
        {
            tabButtons[tab]->HideWindow();
            if (tabPanels[tab])
                tabPanels[tab]->HideWindow();
        }
    }
    else
    {
        selected = tab;
        for (int i = 0; i < 3; ++i)
        {
            if (tabButtons[i])
                tabButtons[i]->SetFlag(1, i == tab);
            if (tabPanels[i])
            {
                if (i == tab)
                {
                    tabPanels[i]->MoveRelativeTo(bar, 1);
                    tabPanels[i]->ShowWindow();
                }
                else
                {
                    tabPanels[i]->HideWindow();
                }
            }
        }
    }
    for (unsigned int j = 0; j < 3; ++j)
    {
        cRZAutoRefCount<cIGZWinBtn_007ABDF0> button;
        if (GetChildAsRecursive(gTabToggleIDs_007ABDF0[j], kIID_cIGZWinBtn, button.AsPPVoid()))
            button->SetChecked(j == selected);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
