// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinBtn.h"
#include "cGZWinCombo.h"
#include "cGZWinFileBrowser.h"
#include "cGZWinGrid.h"
#include "cGZWinText.h"
#include "cGZWinTextEdit.h"
#include "cIGZBuffer.h"
#include "cIGZCOM.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560

cIGZCOM *GZCOM();   // 0x0090DDF1
extern cRZRect gRectB17B2C, gRectB17B3C, gRectB17B4C, gRectB17B5C, gRectB17B6C, gRectB17B7C, gRectB17B8C, gRectB17B9C, gRectB17BAC, gRectB17BBC, gRectB17BCC, gRectB17BDC;
extern const char *gStrB17B18, *gStrB17B1C, *gStrB17B20, *gStrB17B24, *gStrB17B28;   // "OK", "Cancel", "Look in:", "File name:", "Files of type:"

// builds the child controls of the browser
#pragma code_seg(".text$009A1F77")
bool cGZWinFileBrowser::AddControls()
{
	uint32_t black = static_cast<cIGZGraphicSystem *>(cGraphicSystemPtr())->ConvertRGBValueToNative(0, 0, 0);
	uint32_t white = static_cast<cIGZGraphicSystem *>(cGraphicSystemPtr())->ConvertRGBValueToNative(0xFF, 0xFF, 0xFF);
	if (controlEnabled[0])
	{
		if (!GZCOM()->GetClassObject(0xDAA6B9BF, 0xDAA6B9BE, (void **)&driveGrid))
		{
			cIGZWinGrid *o = new cGZWinGrid(0x19BFF);
			driveGrid = o;
			o->AddRef();
		}
		driveGrid->AsIGZWin()->SetID(0xBAA55D50);
		driveGrid->AsIGZWin()->SetArea(gRectB17B2C);
		driveGrid->ActLikeAListbox(2, 0, true);
		if (defaultFont)
			driveGrid->SetDefaultFont(defaultFont);
		driveGrid->SetGridColors(0x40000000, 0x40000000);
		driveGrid->SetBackgroundColor(white);
		driveGrid->SetGutters(1, 1, 1, 1);
		driveGrid->SetOutlineUse(outlineUse, black);
		driveGrid->SetDefaultFontColor(black, 0);
		driveGrid->SetDefaultFontColor(white, 1);
		driveGrid->ClearFlag(0x800);
		driveGrid->ClearFlag(2);
		driveGrid->ClearFlag(4);
		driveGrid->SetFlag(0x20000);
		driveGrid->AsIGZWin()->SetH(rowHeight + 2);
		driveGrid->SetCellFormat(-1, -1, driveField);
		ChildAdd(driveGrid->AsIGZWin());
	}
	if (controlEnabled[2])
	{
		cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
		if (!GZCOM()->GetClassObject(0x22ECFC47, 0x8810, (void **)&driveListButton))
		{
			cIGZWinBtn *o = new cGZWinBtn;
			driveListButton = o;
			o->AddRef();
		}
		driveListButton->AsIGZWin()->SetID(0xBAA55D52);
		driveListButton->AsIGZWin()->SetArea(gRectB17B3C);
		driveListButton->SetBtnFlag(0x20, false);
		cIGZBuffer *img = ctrlMgr ? ctrlMgr->SystemBMP(0x68963ED8) : 0;
		if (img)
			img->AddRef();
		else
			CreateComboDownArrowBuffer(&img);
		driveListButton->SetStyle(2, img, img->GetBufferArea());
		img->Release();
		ChildAdd(driveListButton->AsIGZWin());
	}
	if (controlEnabled[5])
	{
		if (!GZCOM()->GetClassObject(0xDAA6B9BF, 0xDAA6B9BE, (void **)&fileGrid))
		{
			cIGZWinGrid *o = new cGZWinGrid(0x19BFF);
			fileGrid = o;
			o->AddRef();
		}
		fileGrid->AsIGZWin()->SetID(0xBAA55D55);
		fileGrid->AsIGZWin()->SetArea(gRectB17B4C);
		fileGrid->ActLikeAListbox(columnCount, 1, false);
		if (defaultFont)
			fileGrid->SetDefaultFont(defaultFont);
		fileGrid->SetGridColors(columnGridColor, lineGridColor);
		fileGrid->SetBackgroundColor(white);
		fileGrid->SetDefaultFontColor(black, 0);
		fileGrid->SetDefaultFontColor(white, 1);
		fileGrid->SetGutters(1, 1, 1, 1);
		fileGrid->SetOutlineUse(outlineUse, black);
		fileGrid->ClearFlag(2);
		fileGrid->SetFlag(0x20000);
		ChildAdd(fileGrid->AsIGZWin());
	}
	if (controlEnabled[3])
	{
		if (!GZCOM()->GetClassObject(0x22ECFC47, 0x8810, (void **)&parentDirectoryButton))
		{
			cIGZWinBtn *o = new cGZWinBtn;
			parentDirectoryButton = o;
			o->AddRef();
		}
		parentDirectoryButton->AsIGZWin()->SetID(0xBAA55D53);
		parentDirectoryButton->AsIGZWin()->SetArea(gRectB17B5C);
		parentDirectoryButton->SetBtnFlag(0x20, false);
		if (buttonBuffers[2])
		{
			parentDirectoryButton->SetBuffer(buttonBuffers[2]);
			parentDirectoryButton->SetStyle(2, buttonBuffers[2], 0);
		}
		ChildAdd(parentDirectoryButton->AsIGZWin());
	}
	if (controlEnabled[4])
	{
		if (!GZCOM()->GetClassObject(0x22ECFC47, 0x8810, (void **)&newDirectoryButton))
		{
			cIGZWinBtn *o = new cGZWinBtn;
			newDirectoryButton = o;
			o->AddRef();
		}
		newDirectoryButton->AsIGZWin()->SetID(0xBAA55D54);
		newDirectoryButton->AsIGZWin()->SetArea(gRectB17B6C);
		newDirectoryButton->SetBtnFlag(0x20, false);
		if (buttonBuffers[3])
		{
			newDirectoryButton->SetBuffer(buttonBuffers[3]);
			newDirectoryButton->SetStyle(2, buttonBuffers[3], 0);
		}
		ChildAdd(newDirectoryButton->AsIGZWin());
	}
	if (controlEnabled[6])
	{
		if (!GZCOM()->GetClassObject(0x231A1C58, 0x231A1C57, (void **)&nameEdit))
		{
			cIGZWinTextEdit *o = new cGZWinTextEdit(0x11FF);
			nameEdit = o;
			o->AddRef();
		}
		nameEdit->AsIGZWin()->SetID(0xBAA55D56);
		nameEdit->AsIGZWin()->SetArea(gRectB17B7C);
		nameEdit->SetFlag(0x200);
		nameEdit->SetFlag(0x800);
		nameEdit->SetFont(defaultFont);
		nameEdit->SetFontColor(0, black);
		nameEdit->SetFontColor(1, white);
		nameEdit->SetFontColor(4, white);
		nameEdit->SetFontColor(5, black);
		ChildAdd(nameEdit->AsIGZWin());
	}
	if (controlEnabled[7])
	{
		if (!GZCOM()->GetClassObject(0x59B, 0x412CE496, (void **)&filterCombo))
		{
			cIGZWinCombo *o = new cGZWinCombo(true);
			filterCombo = o;
			o->AddRef();
		}
		filterCombo->AsIGZWin()->SetID(0xBAA55D57);
		filterCombo->AsIGZWin()->SetArea(gRectB17B8C);
		filterCombo->SetEditable(false);
		filterCombo->SetFont(defaultFont);
		filterCombo->AsIGZWin()->SetFillColor(white);
		ChildAdd(filterCombo->AsIGZWin());
		filterCombo->SetFontColor(0, black);
		filterCombo->SetFontColor(2, white);
		filterCombo->SetHighlightColor(black);
		if (!filterSetDescriptions.empty())
		{
			int32_t n = filterSetDescriptions.size();
			for (int32_t i = 0; i < n; i++)
				filterCombo->InsertString(filterSetDescriptions[i], i);
			filterCombo->SetSelection(currentFilterSet, false);
		}
	}
	if (controlEnabled[8])
	{
		if (!GZCOM()->GetClassObject(0x22ECFC47, 0x8810, (void **)&okButton))
		{
			cIGZWinBtn *o = new cGZWinBtn;
			okButton = o;
			o->AddRef();
		}
		okButton->AsIGZWin()->SetID(0xBAA55D58);
		okButton->AsIGZWin()->SetArea(gRectB17B9C);
		okButton->AsIGZWin()->SetCaption(cRZString(gStrB17B18));
		okButton->SetStyle(2, 0, 0);
		okButton->SetBtnFlag(0x20, false);
		if (buttonBuffers[0])
			okButton->SetBuffer(buttonBuffers[0]);
		ChildAdd(okButton->AsIGZWin());
	}
	if (controlEnabled[9])
	{
		if (!GZCOM()->GetClassObject(0x22ECFC47, 0x8810, (void **)&cancelButton))
		{
			cIGZWinBtn *o = new cGZWinBtn;
			cancelButton = o;
			o->AddRef();
		}
		cancelButton->AsIGZWin()->SetID(0xBAA55D59);
		cancelButton->AsIGZWin()->SetArea(gRectB17BAC);
		cancelButton->AsIGZWin()->SetCaption(cRZString(gStrB17B1C));
		cancelButton->SetStyle(2, 0, 0);
		cancelButton->SetBtnFlag(0x20, false);
		if (buttonBuffers[1])
			cancelButton->SetBuffer(buttonBuffers[1]);
		ChildAdd(cancelButton->AsIGZWin());
	}
	if (controlEnabled[10])
	{
		if (!GZCOM()->GetClassObject(0x592, 0x212CDC1F, (void **)&lookInLabel))
		{
			cIGZWinText *o = new cGZWinText;
			lookInLabel = o;
			o->AddRef();
		}
		lookInLabel->AsIGZWin()->SetID(0xBAA55D5A);
		lookInLabel->AsIGZWin()->SetArea(gRectB17BBC);
		lookInLabel->AsIGZWin()->SetCaption(cRZString(gStrB17B20));
		lookInLabel->SetTextColor(black);
		lookInLabel->SetWinTextFlag(4, false);
		ChildAdd(lookInLabel->AsIGZWin());
	}
	if (controlEnabled[11])
	{
		if (!GZCOM()->GetClassObject(0x592, 0x212CDC1F, (void **)&fileNameLabel))
		{
			cIGZWinText *o = new cGZWinText;
			fileNameLabel = o;
			o->AddRef();
		}
		fileNameLabel->AsIGZWin()->SetID(0xBAA55D5B);
		fileNameLabel->AsIGZWin()->SetArea(gRectB17BCC);
		fileNameLabel->AsIGZWin()->SetCaption(cRZString(gStrB17B24));
		fileNameLabel->SetTextColor(black);
		fileNameLabel->SetWinTextFlag(4, false);
		ChildAdd(fileNameLabel->AsIGZWin());
	}
	if (controlEnabled[12])
	{
		if (!GZCOM()->GetClassObject(0x592, 0x212CDC1F, (void **)&fileTypeLabel))
		{
			cIGZWinText *o = new cGZWinText;
			fileTypeLabel = o;
			o->AddRef();
		}
		fileTypeLabel->AsIGZWin()->SetID(0xBAA55D5C);
		fileTypeLabel->AsIGZWin()->SetArea(gRectB17BDC);
		fileTypeLabel->AsIGZWin()->SetCaption(cRZString(gStrB17B28));
		fileTypeLabel->SetTextColor(black);
		fileTypeLabel->SetWinTextFlag(4, false);
		ChildAdd(fileTypeLabel->AsIGZWin());
	}
	return true;
}
#pragma code_seg()
