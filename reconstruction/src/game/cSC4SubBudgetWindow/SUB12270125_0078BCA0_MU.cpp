#include "cIGZWin.h"
#include "cIGZWinCombo.h"
#include "cIGZWinSlider.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4NeighborDeal.h"
#include "cISCPropertyHolder.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLString.h"

static bool sHandlingSlider;   // 0x00B4DFC8, set while a slider change is handled; only this function uses it

#pragma code_seg(".text$0078BCA0")
bool cSC4SubBudgetWindow::DoWinMsg(cIGZWin *pWin, uint32_t dwMessageID, uint32_t data1, uint32_t data2, uint32_t data3)
{
	switch (dwMessageID)
	{
	case 5:
		switch (data1)
		{
		case 0xd:
		case 0x73:
			if (!(data2 & 4))
				break;
		case 0x1b:
			if (mInfoWindow)
			{
				pWin->ChildRemove(mInfoWindow);
				mInfoWindow = 0;
			}
			end_dialog(pWin, 0x42b7c353);
			return true;
		}
		break;
	case 3:
		switch (data1)
		{
		case 0xe8711255:
			for (uint32_t i = 0; i < mCombos.size(); ++i)
			{
				if (mCombos[i].controlID == data2)
				{
					cRZAutoRefCount<cIGZWinCombo> combo;
					if (pWin->GetChildWindowFromIDRecursive(data2)->QueryInterface(0x412ce496, combo.AsPPVoid()))
					{
						int pos = combo->GetSelection();
						cISC4NeighborDeal *deal = mCombos[i].deal;
						if (pos == 0)
						{
							if (deal->GetFlags() & 2)
							{
								deal->Cancel();
								combo->RemoveString(pos);
								combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0xca5793c0, 1)), 0);
								combo->SetSelection(0, true);
								deal->SetFlags(1, true);
							}
						}
						else if (!deal->CheckFlagsOr(0x100))
						{
							if (!(deal->GetFlags() & 2))
								deal->Activate();
							if (deal->GetIncAmount2() == 0 || (uint32_t)(deal->GetIncAmount() * pos) <= (uint32_t)deal->GetAmount())
							{
								deal->SetAmount(deal->GetIncAmount() * pos);
								combo->RemoveString(0);
								combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0x2a5794a0, 1)), 0);
							}
							else
							{
								int n = deal->GetAmount() / deal->GetIncAmount2() - deal->GetAmount() / deal->GetIncAmount() + pos;
								deal->SetAmount(deal->GetIncAmount2() * n);
								combo->RemoveString(0);
								combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0x2a5794a0, 1)), 0);
								deal->SetIncAmount(deal->GetIncAmount2());
							}
						}
						combo = 0;
					}
				}
			}
			updateNeighborBudget(pWin);
			break;
		case 0x287259f6:
			return on_button_activated(pWin, data2);
		case 0x887113a4:
		{
			cRZAutoRefCount<cIGZWinSlider> slider;
			if (pWin->GetChildAsRecursive(data2, 0x21325207, slider.AsPPVoid()))
			{
				if (sHandlingSlider)
					break;
				sHandlingSlider = true;
				if (mDepartmentID)
				{
					cISCPropertyHolder *item = get_window_indiv_item(pWin, data2);
					if (item)
					{
						float level = (float)slider->GetValue();
						SetOccupantFundingLevel(item, data2 >= 0xabce500, level);
						updateIndividualBudget(pWin, false);
					}
				}
				else
				{
					for (uint32_t i = 0; i < mSliders.size(); ++i)
					{
						SliderInfo &item = mSliders[i];
						if (item.controlID == data2)
						{
							// read before the slider is asked for its value
							cISC4DepartmentBudget *department = item.department;
							department->SetFundingPercentage((float)slider->GetValue() * 0.01f, 0);
						}
					}
					UpdateValues(pWin);
				}
				sHandlingSlider = false;
			}
			break;
		}
		}
		break;
	case 0xa2bf8ad0:
		return on_init(pWin);
	case 0xa2bf8ad1:
		return on_shutdown(pWin);
	}
	return false;
}
#pragma code_seg()
