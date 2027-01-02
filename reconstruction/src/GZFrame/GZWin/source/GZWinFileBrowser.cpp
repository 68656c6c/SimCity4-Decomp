// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinCombo.h"
#include "cIGZWinGrid.h"
#pragma warning(disable: 4716)

#pragma code_seg(".text$0099FC70")
uint32_t cGZWinFileBrowser::Release()
{
	if (refCount > 1)
		return --refCount;
	FinalRelease();
	return 0;
}

#pragma code_seg(".text$0099FC88")
bool cGZWinFileBrowser::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x3AA52E64)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinFileBrowser *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$0099FCAA")
void cGZWinFileBrowser::EndDialog(uint32_t code)
{
	if (GetFlag(0x1000))
		winMgr->GZWinMsgPost(0xF, (uint32_t)AsIGZWin(), code);
	else
		PostMsg(parent, 1, (uint32_t)AsIGZWin(), 0, 0);
}

#pragma code_seg(".text$0099FCFF")
uint32_t cGZWinFileBrowser::SetFlag(uint32_t flag, bool value)
{
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$0099FD04")
void cGZWinFileBrowser::SetFlagBits(uint32_t flag)
{
	if (!(flag & dialogFlags))
		SetFlags(flag | dialogFlags);
}

#pragma code_seg(".text$0099FD1F")
void cGZWinFileBrowser::SetFlags(uint32_t flags)
{
	if (flags != dialogFlags)
	{
		uint32_t changed = flags ^ dialogFlags;
		dialogFlags = flags;
		if (changed)
		{
			if (changed & 2)
			{
				if (flags & 2)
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
				InvalidateSelfAndParents();
			}
			else if (changed & 0xD)
				UpdatePath();
		}
	}
}

#pragma code_seg(".text$0099FDAB")
void cGZWinFileBrowser::ClearFlagBits(uint32_t flag)
{
	if (flag & dialogFlags)
		SetFlags(dialogFlags & ~flag);
}

#pragma code_seg(".text$0099FDC8")
bool cGZWinFileBrowser::IsFlagBitSet(uint32_t flag)
{
	return (dialogFlags & flag) != 0;
}

#pragma code_seg(".text$0099FDDB")
cIGZWin *cGZWinFileBrowser::GetChildControl(uint32_t id)
{
	return GetChildWindowFromID(id);
}

#pragma code_seg(".text$0099EE5A")
void cGZWinFileBrowser::SetIconBuffer(uint32_t index, cIGZBuffer *buffer)
{
	if (index < 7)
	{
		cIGZBuffer **slot = &iconBuffers[index];
		if (buffer != *slot)
		{
			if (buffer)
				buffer->AddRef();
			if (*slot)
				(*slot)->Release();
			*slot = buffer;
		}
	}
}

#pragma code_seg(".text$009A0081")
bool cGZWinFileBrowser::RemoveAllFilters()
{
	ClearFilterList();
}

#pragma code_seg(".text$009A0089")
void cGZWinFileBrowser::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	layoutDirty = true;
	InvalidateSelfAndParents();
	cGZWin::SetArea(left, top, right, bottom);
}

#pragma code_seg(".text$009A00B6")
bool cGZWinFileBrowser::SetCurrentDirectoryLocation(cIGZString *path)
{
	SetDefaultDirectoryLocation(path);
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A00DA")
bool cGZWinFileBrowser::GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b)
{
	*id = selectionId;
	*a = defaultSelection;
	return true;
}

#pragma code_seg(".text$009A00FC")
bool cGZWinFileBrowser::GetSelectionInternal(Selection *out)
{
	out->type = selected.type;
	out->filterValue = selected.filterValue;
	out->path = &selected.path;
	out->directory = &selected.directory;
	out->name = &selected.name;
	return true;
}

#pragma code_seg(".text$009A0131")
bool cGZWinFileBrowser::SetNewDirectoryName(cIGZString *name)
{
	cIGZString &target = *reinterpret_cast<cIGZString *>(&newDirectoryName);
	target = *name;
	return true;
}

#pragma code_seg(".text$009A0145")
bool cGZWinFileBrowser::SetFileSort(uint32_t column, uint32_t direction)
{
	order.fileSortColumn = column;
	order.fileSortDirection = direction;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0170")
bool cGZWinFileBrowser::GetFileSort(uint32_t *column, uint32_t *direction)
{
	*column = order.fileSortColumn;
	*direction = order.fileSortDirection;
	return true;
}

#pragma code_seg(".text$009A018D")
bool cGZWinFileBrowser::SetDirectorySort(uint32_t direction)
{
	order.directorySort = direction;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A01AE")
bool cGZWinFileBrowser::GetDirectorySort(uint32_t *direction)
{
	*direction = order.directorySort;
	return true;
}

#pragma code_seg(".text$009A03B8")
cIGZFont *cGZWinFileBrowser::GetNameFieldFont()
{
	return nameField.font;
}

#pragma code_seg(".text$009A03AA")
uint32_t cGZWinFileBrowser::GetNameFieldColors(int32_t index)
{
	return nameField.colors[index];
}

#pragma code_seg(".text$009A03BF")
int32_t cGZWinFileBrowser::GetNameFieldAlignment()
{
	return (int8_t)nameField.alignment;
}

#pragma code_seg(".text$009A031A")
bool cGZWinFileBrowser::SetNameFieldFont(cIGZFont *font)
{
	if (font != nameField.font)
	{
		if (font)
			font->AddRef();
		if (nameField.font)
			nameField.font->Release();
		nameField.font = font;
		layoutDirty = true;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009A0363")
bool cGZWinFileBrowser::SetNameFieldColors(int32_t index, uint32_t color)
{
	nameField.colors[index] = color;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0389")
bool cGZWinFileBrowser::SetNameFieldAlignment(int8_t alignment)
{
	nameField.alignment = alignment;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0465")
cIGZFont *cGZWinFileBrowser::GetTypeFieldFont()
{
	return typeField.font;
}

#pragma code_seg(".text$009A0457")
uint32_t cGZWinFileBrowser::GetTypeFieldColors(int32_t index)
{
	return typeField.colors[index];
}

#pragma code_seg(".text$009A046C")
int32_t cGZWinFileBrowser::GetTypeFieldAlignment()
{
	return (int8_t)typeField.alignment;
}

#pragma code_seg(".text$009A03C7")
bool cGZWinFileBrowser::SetTypeFieldFont(cIGZFont *font)
{
	if (font != typeField.font)
	{
		if (font)
			font->AddRef();
		if (typeField.font)
			typeField.font->Release();
		typeField.font = font;
		layoutDirty = true;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009A0410")
bool cGZWinFileBrowser::SetTypeFieldColors(int32_t index, uint32_t color)
{
	typeField.colors[index] = color;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0436")
bool cGZWinFileBrowser::SetTypeFieldAlignment(int8_t alignment)
{
	typeField.alignment = alignment;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0512")
cIGZFont *cGZWinFileBrowser::GetDriveFieldFont()
{
	return driveField.font;
}

#pragma code_seg(".text$009A0504")
uint32_t cGZWinFileBrowser::GetDriveFieldColors(int32_t index)
{
	return driveField.colors[index];
}

#pragma code_seg(".text$009A0519")
int32_t cGZWinFileBrowser::GetDriveFieldAlignment()
{
	return (int8_t)driveField.alignment;
}

#pragma code_seg(".text$009A0474")
bool cGZWinFileBrowser::SetDriveFieldFont(cIGZFont *font)
{
	if (font != driveField.font)
	{
		if (font)
			font->AddRef();
		if (driveField.font)
			driveField.font->Release();
		driveField.font = font;
		layoutDirty = true;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009A04BD")
bool cGZWinFileBrowser::SetDriveFieldColors(int32_t index, uint32_t color)
{
	driveField.colors[index] = color;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A04E3")
bool cGZWinFileBrowser::SetDriveFieldAlignment(int8_t alignment)
{
	driveField.alignment = alignment;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0542")
uint32_t cGZWinFileBrowser::GetIconColumnWidth()
{
	return columns[0].width;
}

#pragma code_seg(".text$009A0521")
bool cGZWinFileBrowser::SetIconColumnWidth(uint32_t width)
{
	columns[0].width = width;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A056A")
uint32_t cGZWinFileBrowser::GetTypeColumnWidth()
{
	return columns[2].width;
}

#pragma code_seg(".text$009A0549")
bool cGZWinFileBrowser::SetTypeColumnWidth(uint32_t width)
{
	columns[2].width = width;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0592")
uint32_t cGZWinFileBrowser::GetRowHeight()
{
	return rowHeight;
}

#pragma code_seg(".text$009A0571")
bool cGZWinFileBrowser::SetRowHeight(uint32_t height)
{
	rowHeight = height;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0599")
bool cGZWinFileBrowser::SetLineGrid(bool enabled, uint32_t color)
{
	if (enabled)
		lineGridColor = color;
	else
		lineGridColor = 0x40000000;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A05CD")
bool cGZWinFileBrowser::GetLineGrid(bool *enabled, uint32_t *color)
{
	uint32_t value = lineGridColor;
	*color = value;
	*enabled = value != 0x40000000;
	return true;
}

#pragma code_seg(".text$009A05EC")
bool cGZWinFileBrowser::SetColumnGrid(bool enabled, uint32_t color)
{
	if (enabled)
		columnGridColor = color;
	else
		columnGridColor = 0x40000000;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0620")
bool cGZWinFileBrowser::GetColumnGrid(bool *enabled, uint32_t *color)
{
	uint32_t value = columnGridColor;
	*color = value;
	*enabled = value != 0x40000000;
	return true;
}

#pragma code_seg(".text$009A063F")
bool cGZWinFileBrowser::SetHighlightColor(uint32_t a, uint32_t b)
{
	nameField.colors[4] = a;
	typeField.colors[4] = a;
	iconField.colors[4] = a;
	driveField.colors[4] = a;
	nameField.colors[5] = b;
	typeField.colors[5] = b;
	iconField.colors[5] = b;
	driveField.colors[5] = b;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A068E")
bool cGZWinFileBrowser::GetHighlightColor(uint32_t *a, uint32_t *b)
{
	*a = nameField.colors[4];
	*b = nameField.colors[5];
	return true;
}

#pragma code_seg(".text$009A06AB")
bool cGZWinFileBrowser::SetGutters(uint32_t a, uint32_t b, uint32_t c)
{
	gutter0 = a;
	gutter1 = b;
	gutter2 = c;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A06E0")
bool cGZWinFileBrowser::GetGutters(uint32_t *a, uint32_t *b, uint32_t *c)
{
	*a = gutter0;
	*b = gutter1;
	*c = gutter2;
	return true;
}

#pragma code_seg(".text$009A0709")
bool cGZWinFileBrowser::SetDefaultFont(cIGZFont *font)
{
	defaultFont = font;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A072A")
cIGZFont *cGZWinFileBrowser::GetDefaultFont()
{
	return defaultFont;
}

#pragma code_seg(".text$009A0731")
bool cGZWinFileBrowser::SetParentDirectoryText(cIGZString *text)
{
	cIGZString &target = *reinterpret_cast<cIGZString *>(&parentDirectoryText);
	target = *text;
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A075B")
bool cGZWinFileBrowser::SetOutlineUse(bool use)
{
	if (use != outlineUse)
	{
		layoutDirty = true;
		outlineUse = use;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009A0782")
bool cGZWinFileBrowser::GetOutlineUse()
{
	return outlineUse;
}

#pragma code_seg(".text$009A0789")
bool cGZWinFileBrowser::SetDriveListSize(uint32_t size)
{
	driveListSize = size;
	if (size < 4)
		driveListSize = 4;
	return true;
}

#pragma code_seg(".text$009A07A3")
uint32_t cGZWinFileBrowser::GetDriveListSize()
{
	return driveListSize;
}

#pragma code_seg(".text$009A0871")
cIGZBuffer *cGZWinFileBrowser::GetBackgroundImage()
{
	return bgImage;
}

#pragma code_seg(".text$009A08B7")
bool cGZWinFileBrowser::GetBackgroundTransparent()
{
	return bgOpaque == 0;
}

#pragma code_seg()

#pragma code_seg(".text$009A07AA")
bool cGZWinFileBrowser::SetBackgroundColor(uint32_t color)
{
	uint8_t red, green, blue;
	RZGetGraphicSystem()->ConvertNativeValueToRGB(color, red, green, blue);
	bgColor = ((((0xFFFFFF00 | red) << 8) | green) << 8) | blue;
	bgOpaque = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A0828")
bool cGZWinFileBrowser::SetBackgroundImage(cIGZBuffer *image)
{
	if (image != bgImage)
	{
		if (image)
			image->AddRef();
		if (bgImage)
			bgImage->Release();
		bgImage = image;
		bgOpaque = true;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009A0878")
void cGZWinFileBrowser::SetBackgroundTransparent(bool transparent)
{
	bgOpaque = !transparent;
	if (transparent)
	{
		SetFlag(0x20000, true);
		SetFlag(0x40000, true);
	}
}

#pragma code_seg(".text$009A08C3")
bool cGZWinFileBrowser::Slot99()
{
	if (driveListGrid)
	{
		ChildDelete(driveListGrid->AsIGZWin());
		driveListGrid->Release();
		driveListGrid = 0;
	}
	return true;
}

#pragma code_seg(".text$009A0D7B")
bool cGZWinFileBrowser::SetCurrentFilterSet(uint32_t index)
{
	if (index < filterSets.size())
	{
		currentFilterSet = index;
		if (filterCombo)
			filterCombo->SetSelection(index, false);
		layoutDirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg()
bool __cdecl RZIsValidDirectory(const cRZString &path);   // 0x0091B6CA

#pragma code_seg(".text$009A41CA")
bool cGZWinFileBrowser::SetDefaultDirectoryLocation(cIGZString *path)
{
	cRZString candidate(*path);
	if (RZIsValidDirectory(candidate))
	{
		currentDirectory = candidate;
		return true;
	}
	currentDirectory = string184;
	return false;
}

#pragma code_seg(".text$009A44A8")
bool cGZWinFileBrowser::ChangeDirectory(cIGZString *path)
{
	cRZString candidate(*path);
	if (RZIsValidDirectory(candidate))
	{
		currentDirectory = candidate;
		UpdatePath();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A3AF3")
bool cGZWinFileBrowser::UpdatePath()
{
	if (!RZIsValidDirectory(currentDirectory))
		currentDirectory = string184;
	cGZMessage msg;
	msg.data1 = GetID();
	msg.data3 = 0;
	msg.type = 0x7ABE7205;
	msg.data2 = (uint32_t)&currentDirectory;
	SendMsg(notificationTarget, msg);
	UpdateDirectoryList();
	UpdateFileList();
	return true;
}

#pragma code_seg()

bool __cdecl RZFunc91BF93(cRZString *path, int flag);   // 0x0091BF93

#pragma code_seg(".text$009A323A")
bool cGZWinFileBrowser::SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b)
{
	selectionId = id;
	cIGZString &target = defaultSelection;
	target = *a;
	defaultSelection.append(cRZString(*b));
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009A2C2F")
bool cGZWinFileBrowser::DeleteDirectory(cIGZString *path)
{
	cRZString candidate(*path);
	std::string *current = &currentDirectory;
	if (candidate.find(current->c_str(), 0, current->size()) == 0 && candidate.size() != currentDirectory.size() && RZFunc91BF93(&candidate, 1))
	{
		UpdatePath();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A0DCB")
bool cGZWinFileBrowser::GetDirectoryTextA(cIGZString *out)
{
	out->FromChar(currentDirectory.c_str(), currentDirectory.length());
	return true;
}

#pragma code_seg(".text$009A0DE9")
bool cGZWinFileBrowser::GetParentDirectoryText(cIGZString *out)
{
	out->FromChar(parentDirectoryText.c_str(), parentDirectoryText.length());
	return true;
}

#pragma code_seg()
