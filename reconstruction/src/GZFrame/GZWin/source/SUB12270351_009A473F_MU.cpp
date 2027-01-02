// flags: o1
// cGZWinFileBrowser::PullDriveListDown (0x009A473F): makes the pulled-down drive list, a second grid below the closed one, fills it
// with the drives and the directories of the current path and gives it the focus.
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cGZWinGrid.h"
#include "cIGZCOM.h"
#include "cIGZWinMgr.h"

cIGZCOM *GZCOM();   // 0x0090DDF1
void __cdecl FitStringIntoWidth_009A3B67(cRZString &str, int32_t maxWidth, cIGZFont *font);   // 0x009A3B67

#pragma code_seg(".text$009A473F")
bool cGZWinFileBrowser::PullDriveListDown()
{
	if (!GZCOM()->GetClassObject(0xDAA6B9BF, 0xDAA6B9BE, reinterpret_cast<void **>(&driveListGrid)))
	{
		driveListGrid = new cGZWinGrid(0x19BFF);
		driveListGrid->AddRef();
	}
	bool tooMany;
	uint32_t visibleRows;
	if (driveList.size() > driveListSize)
	{
		tooMany = true;
		visibleRows = driveListSize;
	}
	else
	{
		tooMany = false;
		visibleRows = driveList.size();
	}
	driveListGrid->AsIGZWin()->SetID(0xBAA55D51);
	driveListGrid->ActLikeAListbox(driveRowCount + 8, 1, false);
	if (defaultFont)
		driveListGrid->SetDefaultFont(defaultFont);
	driveListGrid->SetGridColors(0x40000000, 0x40000000);
	driveListGrid->SetBackgroundColor(MakeFillColor(0xFF, 0xFF, 0xFF));
	driveListGrid->SetGutters(1, 1, 1, 1);
	driveListGrid->SetOutlineUse(outlineUse, 0);
	driveListGrid->ClearFlag(0x800);
	driveListGrid->ClearFlag(2);
	driveListGrid->SetFlag(0x20000);
	driveListGrid->SetFlag(0x80000);
	driveListGrid->AsIGZWin()->SetH(rowHeight * visibleRows + 2);
	driveListGrid->AsIGZWin()->SetW(driveGrid->AsIGZWin()->GetW());
	driveListGrid->AsIGZWin()->GZWinMoveTo(driveGrid->AsIGZWin()->GetL(), driveGrid->AsIGZWin()->GetB() - 1);
	driveListGrid->SetColumnWidth(0, driveRowCount, static_cast<uint32_t>(columns[0].width) * 9 / 16);
	driveListGrid->SetColumnWidth(driveRowCount, 1, 300);
	uint32_t row = 0;
	std::list<DriveListEntry *>::iterator it = driveList.begin();
	std::list<DriveListEntry *>::iterator end = driveList.end();
	while (it != end)
	{
		DriveListEntry *entry = *it;
		driveListGrid->SetCellFormat(-1, row, driveField);
		if (entry->icon)
		{
			driveListGrid->SetCellBitmap(entry->depth, row, entry->icon, 1);
			driveListGrid->SetCellFormat(entry->depth, row, iconField);
		}
		int32_t maxWidth = driveListGrid->AsIGZWin()->GetW() - ((entry->depth + 1) * columns[0].width + 2);
		if (tooMany)
			maxWidth -= unknown314;
		cRZString text(entry->name);
		if (driveField.font)
			FitStringIntoWidth_009A3B67(text, maxWidth, driveField.font);
		else
			FitStringIntoWidth_009A3B67(text, maxWidth, defaultFont);
		driveListGrid->SetCellTextValue(entry->depth + 2, row, text.data(), text.size(), 1, false);
		++row;
		++it;
	}
	driveListGrid->SetRowHeight(0, driveList.size(), rowHeight);
	ChildAdd(driveListGrid->AsIGZWin());
	driveListGrid->ScrollToRow(0);
	driveListGrid->SetSelection(0, selectedDrive);
	driveListGrid->Refresh();
	if (!driveListGrid->IsCellVisible(0, selectedDrive))
		driveListGrid->ScrollToRow(selectedDrive - visibleRows + 1);
	winMgr->GZSetFocus(driveListGrid->AsIGZWin());
	driveListGrid->MakeDropDown();
	return true;
}
#pragma code_seg()
