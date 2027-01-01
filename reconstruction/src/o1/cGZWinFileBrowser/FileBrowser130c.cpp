// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinCtrlMgr.h"

#pragma code_seg(".text$009A3CC1")
bool cGZWinFileBrowser::Init()
{
	if (IsInitialized())
		return true;
	cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
	cGZWin::Init();
	SetW(0x18C);
	SetH(0xEC);
	LoadDefaultIcon(0);
	LoadDefaultIcon(1);
	LoadDefaultIcon(2);
	LoadDefaultIcon(3);
	LoadDefaultIcon(4);
	LoadDefaultIcon(5);
	LoadDefaultIcon(6);
	Slot93();
	Slot94();
	if (currentDirectory.empty())
		currentDirectory = string184;
	bgColor = 0xFF7C90FF;
	SetFileListLayout3(0, 5, 1);
	if (defaultFont == 0 && ctrlMgr)
	{
		defaultFont = ctrlMgr->SystemFont(0x68963C4C);
		if (defaultFont)
		{
			defaultFont->AddRef();
			if ((uint32_t)defaultFont->CharHeight(0, 0) > rowHeight)
				rowHeight = (uint32_t)defaultFont->CharHeight(0, 0);
		}
	}
	SetGutters(5, 5, 5);
	SetIconColumnWidth(unknown2E8);
	SetTypeColumnWidth(unknown2E8);
	SetRowHeight(rowHeight);
	SetLineGrid(false, 0);
	SetColumnGrid(false, 0);
	iconField.verticalAlignment = 6;
	driveField.verticalAlignment = 6;
	SetHighlightColor(MakeFillColor(0xFF, 0xFF, 0xFF), MakeFillColor(8, 0x24, 0x6B));
	SetOutlineUse(true);
	if (IsFlagBitSet(2))
	{
		SetFlag(0x20000, false);
		SetFlag(0x40000, false);
		SetFlag(0x10000, true);
	}
	else
	{
		SetFlag(0x20000, true);
		SetFlag(0x40000, true);
	}
	cIGZUnknown *img = ctrlMgr ? ctrlMgr->SystemBMP(0x683DB4E5) : 0;
	if (img)
		img->AddRef();
	else
		CreateDefaultButtonBuffer(2, &img);
	SetButtonBuffer(2, reinterpret_cast<cIGZBuffer *>(img));
	img->Release();
	img = ctrlMgr->SystemBMP(0x683DB4E6);
	if (img)
		img->AddRef();
	else
		CreateDefaultButtonBuffer(3, &img);
	SetButtonBuffer(3, reinterpret_cast<cIGZBuffer *>(img));
	img->Release();
	img = 0;
	if (AddControls())
	{
		SetCurrentFilterSet(currentFilterSet);
		Slot92();
		UpdatePath();
	}
	layoutDirty = false;
	return true;
}
#pragma code_seg()
