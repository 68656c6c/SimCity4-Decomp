#include <algorithm>
#include <list>
#include "cIGZWin.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISCPropertyHolder.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"
#include "cSLString.h"

extern cISC4City *DAT_00b43cec;
class cIGZWinCtrlMgr;
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$00786690")
void cSC4SubBudgetWindow::initIndividualBudget(cIGZWin *window)
{
	uint32_t bitmapID = 0xabce200;
	cRZString title;
	cRZString nameHeader;
	cRZString levelHeader;
	cRZString extraHeader;
	cRZString costHeader;
	RZGetWinCtrlMgr();
	cISC4DepartmentBudget *department = DAT_00b43cec->GetBudgetSimulator()->GetDepartmentBudget(mDepartmentID);
	std::list<cRZAutoRefCount<cISCPropertyHolder> > occupants;
	mPurpose = 0;
	mPurpose2 = 0;
	switch (mDepartmentID)
	{
	case 0x28f55a9f:
		mPurpose = 0xea567bc3;
		mPurpose2 = 0;
		title = cSLString(0x6a3ff01c, 0x4c04a33a, true);
		break;
	case 0x4a538cc6:
	case 0x09188f4c:
		mPurpose = 0xea5654b6;
		mPurpose2 = 0x4a5654ba;
		title = cSLString(0x6a3ff01c, 0x6c04a35e, true);
		extraHeader = cSLString(0x6a3ff01c, 0x0c04a37a, true);
		break;
	case 0x8910bc8a:
		mPurpose = 0xca58e540;
		mPurpose2 = 0;
		title = cSLString(0x6a3ff01c, 0x2c04a366, true);
		break;
	case 0xa2963983:
	case 0xa2963984:
		mPurpose = 0x0a567baa;
		mPurpose2 = 0;
		title = cSLString(0x6a3ff01c, 0x8c04a34b, true);
		break;
	case 0x09188f42:
	case 0xaa538cb3:
		mPurpose = 0xca565486;
		mPurpose2 = 0xea56549e;
		title = cSLString(0x6a3ff01c, 0x4c04a355, true);
		extraHeader = cSLString(0x6a3ff01c, 0x6c04a36e, true);
		break;
	}
	department->GetLocallyFundedItemsByPurpose(mPurpose, reinterpret_cast<std::list<cISCPropertyHolder *> &>(occupants));
	mExpenseRows = occupants.size();
	float maxPercent = department->GetMaxAllowedFundingPercentage()->value * 100.0f;
	int32_t offset = static_cast<int32_t>(9000.0f / maxPercent - 12.0f);
	cSLBuffer buffer(0x856ddbac, 0x46a006b0, 0x2bfeb0cc, 1, false);
	mWidth = buffer.mBuffer->GetBufferArea()->right;
	mRowHeight = buffer.mBuffer->GetBufferArea()->bottom / 2;
	if (mExpenseRows == 0)
	{
		cSLString text(0x6a3ff01c, 0x4a5cb4b6, true);
		SetEmptyWindow(window, title, text);
		mInitialized = true;
		return;
	}
	int rows = mExpenseRows;
	rows = std::min(rows, 9);
	if ((uint32_t)rows > 9)
		rows = 9;
	SetupWindowIndiv(window, rows);
	int top = mExpenseY;
	add_text(mContentWindow, 0xabcde00, 0x14, 8, title, 0, 0x4a809916, 0x44, 0x55, 0x66);
	nameHeader = cSLString(0x6a3ff01c, 0xac04a30f, true);
	levelHeader = cSLString(0x6a3ff01c, 0x4c04a321, true);
	costHeader = cSLString(0x6a3ff01c, 0xcc04a330, true);
	add_text(mContentWindow, 0xabcde01, 0x15, mExpenseY - mRowHeight, nameHeader, 0, 0xea85d304, 0x44, 0x55, 0x66);
	add_fixed_text(mContentWindow, 0xabcde02, 0x96, mExpenseY - mRowHeight, 0xbe, levelHeader, 3, 0xea85d304, 0x44, 0x55, 0x66);
	add_fixed_text(mContentWindow, 0xabcde03, 0xff, mExpenseY - mRowHeight, 0xbe, extraHeader, 3, 0xea85d304, 0x44, 0x55, 0x66);
	add_fixed_text(mContentWindow, 0xabcde04, 0x15e, mExpenseY - mRowHeight, 0xdc, costHeader, 3, 0xea85d304, 0x44, 0x55, 0x66);
	add_fixed_text(mContentWindow, 0xabcde05, 0x1d6, mExpenseY - mRowHeight, 0x87, mExpenseValueLabel, 6, 0xea85d304, 0x44, 0x55, 0x66);
	uint32_t id = 0xabcde06;
	mTotal = 0;
	uint32_t sliderID = 0xabce400;
	for (int i = 0; i < rows; i++)
	{
		add_text_button(window, id++, 0x15, mExpenseY, 0xb1, cRZString(), 1, 0xac0c7170, 0x44, 0x55, 0x66);
		add_Bitmap(0x140155c8, offset + 200, mExpenseY, window, bitmapID);
		bitmapID++;
		add_slider(window, sliderID, 0xc8, mExpenseY, 0x5a, 1, 0, static_cast<int32_t>(maxPercent), 0);
		add_Bitmap(0x140155c8, offset + 0x131, mExpenseY, window, bitmapID);
		bitmapID++;
		add_slider(window, sliderID + 0x100, 0x131, mExpenseY, 0x5a, 1, 0, static_cast<int32_t>(maxPercent), 0);
		add_fixed_text(mContentWindow, id++, 0x190, mExpenseY, 0x78, cRZString(), 3, 0xea85d305, 0x44, 0x55, 0x66);
		add_fixed_text(mContentWindow, id++, 0x208, mExpenseY, 0x55, cRZString(), 6, 0xea85d305, 0x44, 0x55, 0x66);
		sliderID++;
		mExpenseY += mRowHeight;
	}
	if (!(rows & 1))
		mExpenseY += mRowHeight;
	add_text(mContentWindow, id++, 0x159, mExpenseY, mTotalLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
	add_fixed_text(mContentWindow, id++, 0x208, mExpenseY, 0x55, cRZString(), 6, 0xea85d304, 0x77, 0, 0);
	add_image_button2(window, 0x67, 0xe, mHeight - 0x28, 0x144161eb, 0, true);
	window->GetChildWindowFromIDRecursive(0x67)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x167)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x67)->SetCaption(cRZString(cSLString(0x0a554ae8, 0x2a6cd8fd, true)));
	window->GetChildWindowFromIDRecursive(0x67)->SetNotificationTarget(window);
	add_image_button2(window, 0x6d, mWidth - 0xc3, mHeight - 0x28, 0x144161eb, 0, true);
	window->GetChildWindowFromIDRecursive(0x6d)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x16d)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x6d)->SetCaption(cRZString(cSLString(0x6a231eaa, 0x6a56b0bb, true)));
	window->GetChildWindowFromIDRecursive(0x6d)->SetNotificationTarget(window);
	add_image_button2(window, 0x453, mWidth - 0x21, top + 4, 0x140155cb, 0, false);
	window->GetChildWindowFromIDRecursive(0x453)->SetNotificationTarget(window);
	add_image_button2(window, 0x454, mWidth - 0x21, top + mRowHeight * 8 + 4, 0x140155cc, 0, false);
	window->GetChildWindowFromIDRecursive(0x454)->SetNotificationTarget(window);
	window->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, false);
	if (mExpenseRows <= 9)
		window->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, false);
	updateIndividualBudget(window, true);
	mInitialized = true;
}
#pragma code_seg()
