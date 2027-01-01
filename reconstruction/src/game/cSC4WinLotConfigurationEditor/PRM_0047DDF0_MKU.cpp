#include <string>
#include "cIGZWinMgr.h"
#include "cIGZWinTextEdit.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_0047DDF0   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_0047DDF0 *DAT_00b43ce0_0047DDF0;
extern cIGZWin *DAT_00b43dc8_0047DDF0;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZConvertToUint32A(const char *text);   // 0x0090FE93

#pragma code_seg(".text$0047DDF0")
void cSC4WinLotConfigurationEditor::DoSet3DViewSlopeUI()
{
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe9263d4c);
	cIGZWin *parent = DAT_00b43dc8_0047DDF0;
	cIGZWin *window = SC4CreateWindowFromScript(key, parent, 0xc9264be2);
	if (window)
	{
		cIGZWinTextEdit *edit;
		if (window->GetChildAs(0x89264d48, 0x231a1c57, (void **)&edit))
		{
			cRZString text;
			text.Sprintf("%d", viewSlope);
			edit->SetText(text, false);
			edit->Release();
		}
		window->SetCaption(cRZString("Set Slope of Displayed Lot"));
		DAT_00b43ce0_0047DDF0->StartModal(window, true);
		int32_t button = winMgr->DoModalWin(window);
		DAT_00b43ce0_0047DDF0->EndModal(window);
		winMgr->GZSetFocus(this);
		if (button == 0x42b7c356 && window->GetChildAs(0x89264d48, 0x231a1c57, (void **)&edit))
		{
			cRZString text;
			edit->GetText(text);
			uint32_t slope = RZConvertToUint32A(text.c_str());
			if (slope > lotConfiguration->maximumSlope || slope < lotConfiguration->minimumSlope)
			{
				MessageBoxA(cRZString("Slope is outside min/max values for this lot"), 0);
			}
			else if (slope > 80)
			{
				MessageBoxA(cRZString("Slope limited to 80 degrees"), 0);
			}
			else
			{
				viewSlope = slope;
				Prepare3DView();
				Refresh3DView();
			}
			edit->Release();
		}
		window->Shutdown();
		window->Release();
	}
}
#pragma code_seg()
