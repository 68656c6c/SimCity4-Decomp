#include <string>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"

class cSC4PickSimOwner_00774690
{
public:
	virtual void vfn_0x00_00774690();
	virtual void vfn_0x04_00774690();
	virtual void vfn_0x08_00774690();
	virtual void vfn_0x0c_00774690();
	virtual void vfn_0x10_00774690();
	virtual void vfn_0x14_00774690();
	virtual void vfn_0x18_00774690();
	virtual void vfn_0x1c_00774690();
	virtual void vfn_0x20_00774690();
	virtual void vfn_0x24_00774690();
	virtual void vfn_0x28_00774690();
	virtual cIGZWin *GetMainWindow();   // 0x2c
};
class cSC4PickSimDialog_00774690
{
public:
	virtual void vfn_0x00_00774690();
	virtual void vfn_0x04_00774690();
	virtual void vfn_0x08_00774690();
	virtual cSC4PickSimOwner_00774690 *GetOwner();   // 0x0c
};
extern "C" char *__cdecl _itoa_00774690(int value, char *text, int radix);   // 0x009F0F7A

class cSC4PickSimWinProc_00774690
{
public:
	char pad_0x00[0x10];
	cSC4PickSimDialog_00774690 *dialog;   // 0x10
	char pad_0x14[0x2c];
	uint32_t simCount;       // 0x40
	uint32_t firstPage;      // 0x44
	uint32_t selectedPage;   // 0x48

	void SetScrollButtons();
};

#pragma code_seg(".text$00774690")
void cSC4PickSimWinProc_00774690::SetScrollButtons()
{
	cIGZWin *window = dialog->GetOwner()->GetMainWindow();
	cRZAutoRefCount<cIGZWin> button;
	button = window->GetChildWindowFromIDRecursive(0x12345100);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345101);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345102);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345103);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345104);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345105);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345000);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345001);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345002);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345003);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345004);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345005);
	button->SetFlag(1, true);

	for (uint32_t i = 0; i < 6; i++)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345000 + i);
		if (button)
		{
			char number[3];
			_itoa_00774690(firstPage + i + 1, number, 10);
			button->SetCaption(cRZString(number));
		}
		if (selectedPage == firstPage + i)
		{
			button = window->GetChildWindowFromIDRecursive(0x12345100 + i);
			button->SetFlag(1, true);
			button = window->GetChildWindowFromIDRecursive(0x12345000 + i);
			button->SetFlag(1, false);
			button = window->GetChildWindowFromIDRecursive(0x12345100 + i);
			if (button)
			{
				char number[3];
				_itoa_00774690(firstPage + i + 1, number, 10);
				button->SetCaption(cRZString(number));
			}
		}
	}

	if (firstPage)
	{
		button = window->GetChildWindowFromIDRecursive(0x2a243dfa);
		button->SetFlag(1, true);
	}
	else
	{
		button = window->GetChildWindowFromIDRecursive(0x2a243dfa);
		button->SetFlag(1, false);
	}
	if ((firstPage + 5) * 21 < simCount)
	{
		button = window->GetChildWindowFromIDRecursive(0xca243e04);
		button->SetFlag(1, true);
	}
	else
	{
		button = window->GetChildWindowFromIDRecursive(0xca243e04);
		button->SetFlag(1, false);
	}
	if (simCount <= 105)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345005);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345105);
		button->SetFlag(1, false);
	}
	if (simCount <= 84)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345004);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345104);
		button->SetFlag(1, false);
	}
	if (simCount <= 63)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345003);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345103);
		button->SetFlag(1, false);
	}
	if (simCount <= 42)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345002);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345102);
		button->SetFlag(1, false);
	}
	if (simCount <= 21)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345001);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345101);
		button->SetFlag(1, false);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
