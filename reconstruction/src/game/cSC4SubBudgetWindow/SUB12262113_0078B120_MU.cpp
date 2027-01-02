#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinFlatRect.h"
#include "cIGZWinGen.h"
#include "cISC43DRender.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISCPropertyHolder.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4CameraControl.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"

extern cISC4OrdinanceSimulator *gOrdinanceSimulator;   // 0x00B43D90
extern cISC43DRender *g3DRender;   // 0x00B43DD0
extern float DAT_00b4dfcc_0078B120;
cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$0078B120")
bool cSC4SubBudgetWindow::on_button_activated(cIGZWin *window, uint32_t id)
{
	switch (id)
	{
	case 0xcd:
	{
		cISC4OrdinanceSimulator *simulator = gOrdinanceSimulator;
		for (uint32_t i = 0; i < mOrdinanceCount; i++)
		{
			OrdinanceState &state = mOrdinanceStates[i];
			if (state.on != state.startOn)
				simulator->SetOrdinanceOn(mOrdinanceIDs[i], state.on);
		}
		if (mInfoWindow)
		{
			window->ChildRemove(mInfoWindow);
			mInfoWindow = 0;
		}
		end_dialog(window, 0x42b7c353);
		break;
	}
	case 0xcf:
		RestoreDeals();
		if (mInfoWindow)
		{
			window->ChildRemove(mInfoWindow);
			mInfoWindow = 0;
		}
		end_dialog(window, 0x42b7c353);
		break;
	case 0xce:
		if (mInfoWindow)
		{
			window->ChildRemove(mInfoWindow);
			mInfoWindow = 0;
		}
		end_dialog(window, 0x42b7c353);
		break;
	case 0x6d:
		RestoreStartSettings(window);
	case 0x67:
	case 0x42b7c353:
		end_dialog(window, 0x42b7c353);
		return true;
	case 0x68:
	case 0x384:
		window->ChildRemove(mInfoWindow);
		mInfoWindow = 0;
		break;
	case 0x452:
		if (mIncomeScroll + 9 < mIncomeRows)
			mIncomeScroll += 2;
		if (mIncomeScroll + 9 >= mIncomeRows)
			window->GetChildWindowFromIDRecursive(0x452)->SetFlag(1, false);
		window->GetChildWindowFromIDRecursive(0x451)->SetFlag(1, true);
		if (mBudgetKind == 1)
			updateOrdinanceBudget(window);
		else if (mBudgetKind == 2)
			updateNeighborBudget(window);
		else
			UpdateValues(window);
		break;
	case 0x451:
		if (mIncomeScroll > 0)
			mIncomeScroll -= 2;
		if (mIncomeScroll == 0)
			window->GetChildWindowFromIDRecursive(0x451)->SetFlag(1, false);
		if (mIncomeScroll + 9 < mIncomeRows)
			window->GetChildWindowFromIDRecursive(0x452)->SetFlag(1, true);
		if (mBudgetKind == 1)
			updateOrdinanceBudget(window);
		else if (mBudgetKind == 2)
			updateNeighborBudget(window);
		else
			UpdateValues(window);
		break;
	case 0x385:
	case 0xcc:
		end_dialog(window, 0x42b7c353);
		return true;
	case 0x453:
		if (mExpenseScroll > 0)
			mExpenseScroll -= 2;
		if (mExpenseScroll == 0)
			window->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, false);
		if (mExpenseScroll + 9 < mExpenseRows)
			window->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, true);
		if (mBudgetKind == 1)
			updateOrdinanceBudget(window);
		else if (mBudgetKind == 2)
			updateNeighborBudget(window);
		else if (mDepartmentID)
			updateIndividualBudget(window, false);
		else
			UpdateValues(window);
		break;
	case 0x454:
		if (mExpenseScroll + 9 < mExpenseRows)
			mExpenseScroll += 2;
		if (mExpenseScroll + 9 >= mExpenseRows)
			window->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, false);
		window->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, true);
		if (mBudgetKind == 1)
			updateOrdinanceBudget(window);
		else if (mBudgetKind == 2)
			updateNeighborBudget(window);
		else if (mDepartmentID)
			updateIndividualBudget(window, false);
		else
			UpdateValues(window);
		break;

	default:
		if (id >= 0xabce600 && id < 0xabce700)
		{
			cISC4DepartmentBudget *department = get_window_department(window, id);
			if (department)
				DoIndividualBudgetWindow(department->GetDepartmentID());
		}
		else if (mDepartmentID && id >= 0xabcde00 && id < 0xabcdf00)
		{
			cISCPropertyHolder *item = get_window_indiv_item(window, id);
			if (item)
			{
				cRZAutoRefCount<cISC4Occupant> occupant;
				if (item->QueryInterface(0x26bb767e, occupant.AsPPVoid()))
				{
					cS3DVector3 position;
					position.x = DAT_00b4dfcc_0078B120;
					position.y = DAT_00b4dfcc_0078B120;
					position.z = DAT_00b4dfcc_0078B120;
					occupant->GetPosition(&position);
					// the binary loads the renderer before it pushes the argument of the outer call
					cISC43DRender *render = g3DRender;
					render->GetCameraControl()->SetViewTargetPosition(position);
				}
			}
		}
		else if (id >= 300 && id <= 499)
		{
			uint32_t row = mRowOrdinances[id - 300];
			cIGZWinBtn *button;
			if (window->GetChildWindowFromIDRecursive(id)->QueryInterface(0x8810, reinterpret_cast<void **>(&button)))
			{
				mOrdinanceStates[row].on = button->IsChecked();
				button->Release();
				button = 0;
			}
			updateOrdinanceBudget(window);
		}
		else if (id >= 500 && id <= 699)
		{
			if (mInfoWindow)
			{
				window->ChildRemove(mInfoWindow);
				mInfoWindow = 0;
			}
			uint32_t row = mRowOrdinances[id - 500];
			cIGZWinFlatRect *frame;
			if (window->GetChildWindowFromIDRecursive(id + 0x100)->QueryInterface(0xc2afa76f, reinterpret_cast<void **>(&frame)))
			{
				uint32_t y = frame->AsIGZWin()->GetT();
				cISC4OrdinanceSimulator *simulator = gOrdinanceSimulator;
				cRZAutoRefCount<cIGZWinGen> general;
				if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, general.AsPPVoid()))
				{
					mInfoWindow = general->AsIGZWin();
					general->SetWinGenFlag(1, false);
					general->SetWinGenFlag(2, false);
					general->SetWinGenFlag(0x10000, false);
					general->SetWinGenFlag(0x20, false);
					general->SetWinGenFlag(0x40, false);
					general->SetWinGenFlag(0x1000, true);
					general->SetWinGenFlag(0x2000, true);
					general->SetWinGenFlag(0x4000, true);
					mInfoWindow->SetFlag(0x8000, false);
					mInfoWindow->SetFlag(0x10000, false);
					mInfoWindow->SetFlag(0x200000, false);
					mInfoWindow->SetFlag(0x800, true);
					mInfoWindow->PullToFront();
					mInfoWindow->SetFlag(0x800, false);
					mInfoWindow->SetID(0x423278d);
					window->ChildAdd(mInfoWindow);
					cRZAutoRefCount<cIGZWinGen> textGeneral;
					if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, textGeneral.AsPPVoid()))
					{
						mInfoTextWindow = textGeneral->AsIGZWin();
						textGeneral->SetWinGenFlag(1, false);
						textGeneral->SetWinGenFlag(2, false);
						textGeneral->SetWinGenFlag(0x10000, false);
						textGeneral->SetWinGenFlag(0x20, false);
						textGeneral->SetWinGenFlag(0x40, false);
						textGeneral->SetWinGenFlag(0x1000, true);
						textGeneral->SetWinGenFlag(0x2000, false);
						textGeneral->SetWinGenFlag(0x4000, true);
						mInfoTextWindow->SetFlag(4, true);
						mInfoTextWindow->SetFlag(0x8000, false);
						mInfoTextWindow->SetFlag(0x100, true);
						mInfoTextWindow->SetFlag(0x10000, true);
						mInfoTextWindow->SetFlag(0x200000, true);
						mInfoTextWindow->SetFlag(0x800, false);
						mInfoTextWindow->SetID(0x423278f);
						mInfoWindow->ChildAdd(mInfoTextWindow);
					}
					cSLBuffer image(0x856ddbac, 0x46a006b0, 0x144161e4, 1, false);
					textGeneral->SetBackgroundBitmap(2, image.mBuffer.p);
					uint32_t width = mWidth - 0x3c;
					mInfoWindow->SetSize(width, 0x7d);
					mInfoTextWindow->SetSize(width, 0x7d);
					if (y > mHeight - 0x7d)
						y = mHeight - 0x7d;
					mInfoWindow->GZWinMoveTo(0x1e, y);
					mInfoTextWindow->GZWinMoveTo(0, 0);
					add_text(mInfoTextWindow, 0xabce000, 10, 5, *simulator->GetOrdinanceByID(mOrdinanceIDs[row])->GetName(), 0, 0xea85d307, 0x44, 0x55, 0x66);
					add_text(mInfoTextWindow, 0xabce001, 0xf, 0x19, *simulator->GetOrdinanceByID(mOrdinanceIDs[row])->GetDescription(), 0x63, 0xea85d308, 0x44, 0x55, 0x66);
					add_image_button2(mInfoWindow, 0x384, 0, 0, 0x14416242, 0, false);
					add_image_button2(mInfoWindow, 0x68, width - 0x1f, 0xb, 0x140155b4, 0, false);
					mInfoWindow->GetChildWindowFromIDRecursive(0x384)->SetSize(width, 0x7d);
					mInfoWindow->GetChildWindowFromIDRecursive(0x484)->SetSize(width, 0x7d);
					mInfoWindow->GetChildWindowFromIDRecursive(0x384)->SetNotificationTarget(window);
					mInfoWindow->GetChildWindowFromIDRecursive(0x68)->SetNotificationTarget(window);
				}
				frame->Release();
				frame = 0;
			}
		}
		break;
	}
	return false;
}
#pragma code_seg()
