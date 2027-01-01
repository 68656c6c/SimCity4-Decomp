#ifndef SC4_CGZWINFILEBROWSER_H
#define SC4_CGZWINFILEBROWSER_H

// cGZWinFileBrowser (the name from the Mac build symbols; interface ID 0x3AA52E64 = cIGZWinFileBrowser): the framework's window for
// choosing a file or a directory (constructor 0x009A57C4, 0x364 bytes).
//
// Like cGZWinBtn, the interface is the first base: cIGZWinFileBrowser at +0, cGZWin at +4, own members from +0xDC. The overrides of cGZWin
// are compiled with `this` at +4. The methods of the interface have the names of the Mac symbols where the code agrees with them, else the
// number of their slot. The names of the records and members are ours, except FileListEntry.
//
// 0x009A1F77 creates the child controls by class and interface ID: grids 0xDAA6B9BF, 0xDAA6B9BE; buttons 0x22ECFC47, 0x8810; the text field
// 0x231A1C58, 0x231A1C57; the combo box 0x59B, 0x412CE496; labels 0x592, 0x212CDC1F.

#include <stddef.h>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cFileListColumn.h"
#include "cGZWin.h"
#include "cGZWinGrid.h"
#include "cIGZWinFileBrowser.h"
#include "cRZString.h"

class cIGZBuffer;
class cIGZFont;
class cIGZWinBtn;
class cIGZWinCombo;
class cIGZWinText;
class cIGZWinTextEdit;

class cGZWinFileBrowser : public cIGZWinFileBrowser, public cGZWin
{
public:
	// a file or a directory in the list; the name comes from the arguments of FileBrowserSortFunction in the Mac build
	struct FileListEntry
	{
		FileListEntry();    // 0x009A1EE6
		~FileListEntry();   // 0x009A1DB8

		uint32_t type;          // 0xBAA88501: the parent directory, 0xBAA88502: a directory, 0xBAA88503, 0xBAA88513: a file
		uint32_t filterValue;   // +0x04, of the filter that a file came through
		cIGZBuffer *icon;       // +0x08
		cRZString name;         // +0x0C
		cRZString string20;
		cRZString string34;
	};

	// how the list is sorted: the settings and the function that compares two entries, FileBrowserSortFunction (0x009A3FA7).
	// std::sort (0x009A308D) takes all four by value.
	struct FileListOrder
	{
		uint32_t fileSortColumn;      // 0, 1: by name, up and down; 2, 3: by extension
		uint32_t fileSortDirection;   // the same four values, for files that are equal in the first sort: not really a direction
		uint32_t directorySort;       // 0, 2: directories by name, up; else down. 0, 1: directories before files
		int (__cdecl *compare)(const FileListEntry *a, const FileListEntry *b, uint32_t fileSortColumn, uint32_t fileSortDirection, uint32_t directorySort);
	};

	// one filter of a filter set; whoever deletes one releases its icon first
	struct FilterEntry
	{
		FilterEntry();                  // 0x009A1F0F
		void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)

		uint32_t value;      // given by whoever adds the filter
		cIGZBuffer *icon;    // +0x04, holds a reference
		cRZString pattern;   // +0x08
	};

	// a drive, or a directory of the current path
	struct DriveListEntry
	{
		DriveListEntry();   // 0x009A1F25

		cRZString name;
		uint32_t type;      // +0x14, 0 to 4, from the kind of the drive (0x009A330C). The icons: 0 and 4 iconBuffers[3], 3 [4], 2 [5], 1 [6]. 5: a directory (0x009A4B2E)
		cIGZBuffer *icon;   // +0x18
		uint32_t depth;     // +0x1C, 0: a drive
	};

	// what is selected, with its strings; cIGZWinFileBrowser::Selection gives it out and explains `type`
	struct SelectionStrings
	{
		SelectionStrings();    // 0x009A1F3C
		~SelectionStrings();   // 0x009A1F5B

		uint32_t type;
		uint32_t filterValue;   // +0x04
		cRZString path;         // +0x08
		cRZString directory;    // +0x1C
		cRZString name;         // +0x30
	};

	void SelectFirstDrive();   // 0x009A32AB
	bool GoToParentDirectory();   // 0x009A2BC4
	bool HandleFileListDoubleClick(uint32_t index);   // 0x009A3447
	int32_t GetRowOfEntryByName(cRZString *text);   // 0x009A2CCF
	bool LoadDefaultIcon(uint32_t index);   // 0x009A0EAD
	bool CreateDefaultButtonBuffer(uint32_t index, cIGZUnknown **out);   // 0x009A1163
	bool CreateComboDownArrowBuffer(cIGZBuffer **out);   // 0x009A0FEE
	bool CreateDefaultIcon(uint32_t icon, cIGZBuffer *buffer, cRZRect *rect);   // 0x0099EF11
	cGZWinFileBrowser();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog(uint32_t code);
	virtual void SetFlagBits(uint32_t flag);
	virtual void SetFlags(uint32_t flags);
	virtual void ClearFlagBits(uint32_t flag);
	virtual bool IsFlagBitSet(uint32_t flag);
	virtual uint32_t GetFlagBits();
	virtual cIGZWin *GetChildControl(uint32_t id);
	virtual void EnableChildControl(uint32_t id, bool enable);
	virtual void SetIconBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA(cIGZString *out);
	virtual bool SetDefaultDirectoryLocation(cIGZString *path);
	virtual bool GetDirectoryTextB(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation(cIGZString *path);
	virtual bool Slot18(Selection *out);
	virtual bool SetSelection(cIGZString *path);
	virtual bool GetFilter(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool AddFilter(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool AddFilterSetDescription(cIGZString *name, uint32_t filterIndex);
	virtual bool RemoveFilter(uint32_t value, uint32_t filterIndex);
	virtual bool RemoveFilter(cIGZString *name, uint32_t filterIndex);
	virtual bool RemoveAllFilters();
	virtual bool SetCurrentFilterSet(uint32_t index);
	virtual bool GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName(cIGZString *name);
	virtual void Slot30();
	virtual bool ChangeDirectory(cIGZString *path);
	virtual bool CreateNewDirectory();
	virtual bool DeleteDirectory(cIGZString *path);
	virtual bool GetFileSort(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort(uint32_t *direction);
	virtual bool SetDirectorySort(uint32_t direction);
	virtual bool GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont();
	virtual uint32_t GetNameFieldColors(int32_t index);
	virtual int32_t GetNameFieldAlignment();
	virtual bool SetNameFieldFont(cIGZFont *font);
	virtual bool SetNameFieldColors(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont();
	virtual uint32_t GetTypeFieldColors(int32_t index);
	virtual int32_t GetTypeFieldAlignment();
	virtual bool SetTypeFieldFont(cIGZFont *font);
	virtual bool SetTypeFieldColors(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont();
	virtual uint32_t GetDriveFieldColors(int32_t index);
	virtual int32_t GetDriveFieldAlignment();
	virtual bool SetDriveFieldFont(cIGZFont *font);
	virtual bool SetDriveFieldColors(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment(int8_t alignment);
	virtual uint32_t GetIconColumnWidth();
	virtual bool SetIconColumnWidth(uint32_t width);
	virtual uint32_t GetTypeColumnWidth();
	virtual bool SetTypeColumnWidth(uint32_t width);
	virtual uint32_t GetRowHeight();
	virtual bool SetRowHeight(uint32_t height);
	virtual bool GetLineGrid(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid(bool enabled, uint32_t color);
	virtual bool GetColumnGrid(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid(bool enabled, uint32_t color);
	virtual bool GetHighlightColor(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor(uint32_t a, uint32_t b);
	virtual bool GetGutters(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont();
	virtual bool SetDefaultFont(cIGZFont *font);
	virtual bool GetParentDirectoryText(cIGZString *out);
	virtual bool SetParentDirectoryText(cIGZString *text);
	virtual bool GetOutlineUse();
	virtual bool SetOutlineUse(bool use);
	virtual uint32_t GetDriveListSize();
	virtual bool SetDriveListSize(uint32_t size);
	virtual uint32_t GetBackgroundColor();
	virtual bool SetBackgroundColor(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage();
	virtual bool SetBackgroundImage(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent();
	virtual void SetBackgroundTransparent(bool transparent);
	virtual bool Slot88();
	virtual void FinalRelease();
	virtual bool GetSelectionInternal(Selection *out);
	virtual bool AddControls();
	virtual void Slot92();
	virtual bool Slot93();
	virtual void Slot94();
	virtual bool UpdatePath();
	virtual bool UpdateFileList();
	virtual bool UpdateDirectoryList();
	virtual bool PullDriveListDown();
	virtual bool Slot99();
	virtual bool Slot100(uint32_t a);
	virtual bool HandleDriveListClick(uint32_t row);
	virtual bool HandleSelectionChange(uint32_t index);
	virtual bool HandleSelectionDoubleClick(uint32_t index);
	virtual bool ClearFileList();
	virtual bool ClearDirectoryList();
	virtual bool ClearFilterList();   // 0x009A35F9

protected:
	std::vector<FileListEntry *> entries;                    // +0xDC, the file list
	cIGZWinGrid *driveGrid;                                  // +0xE8, the closed drive list (its window has the ID 0xBAA55D50, the next ones count up)
	cIGZWinGrid *driveListGrid;                              // +0xEC, the drive list pulled down
	cIGZWinBtn *driveListButton;                             // +0xF0, pulls it down
	cIGZWinBtn *parentDirectoryButton;                       // +0xF4
	cIGZWinBtn *newDirectoryButton;                          // +0xF8
	cIGZWinGrid *fileGrid;                                   // +0xFC
	cIGZWinTextEdit *nameEdit;                               // +0x100
	cIGZWinCombo *filterCombo;                               // +0x104
	cIGZWinBtn *okButton;                                    // +0x108
	cIGZWinBtn *cancelButton;                                // +0x10C
	cIGZWinText *lookInLabel;                                // +0x110
	cIGZWinText *fileNameLabel;                              // +0x114
	cIGZWinText *fileTypeLabel;                              // +0x118
	bool controlEnabled[13];                                 // +0x11C, by ID like the controls
	FileListOrder order;                                     // +0x12C
	std::vector<std::vector<FilterEntry *> > filterSets;     // +0x13C
	std::vector<cRZString> filterSetDescriptions;            // +0x148
	uint32_t currentFilterSet;                               // +0x154
	std::list<DriveListEntry *> driveList;                   // +0x158, the drives and the directories of the current path
	bool filterCaseSensitive;                                // +0x15C
	uint32_t dialogFlags;                                    // +0x160
	uint32_t gutter0, gutter1, gutter2;                      // +0x164
	cRZString currentDirectory;                              // +0x170
	cRZString string184;                                     // +0x184
	uint32_t selectionId;                                    // +0x198 (1: a directory, 2: a file)
	uint32_t selectedDrive;                                  // +0x19C, its row in the drive list
	cRZString defaultSelection;                              // +0x1A0
	cRZString parentDirectoryText;                           // +0x1B4
	cRZString newDirectoryName;                              // +0x1C8
	cFileListColumn columns[6];                              // +0x1DC
	uint32_t rowHeight;                                      // +0x224
	uint32_t columnCount;                                    // +0x228
	uint32_t selectedRow;                                    // +0x22C
	uint32_t driveListSize;                                  // +0x230
	uint32_t driveRowCount;                                  // +0x234
	cIGZWinGrid::CellFormat nameField;                       // +0x238
	cIGZWinGrid::CellFormat typeField;                       // +0x25C
	cIGZWinGrid::CellFormat iconField;                       // +0x280
	cIGZWinGrid::CellFormat driveField;                      // +0x2A4
	cIGZFont *defaultFont;                                   // +0x2C8
	cIGZBuffer *iconBuffers[7];                              // +0x2CC: the parent directory, a directory, a file, then the kinds of drives
	uint32_t unknown2E8;                                     // +0x2E8
	uint32_t unknown2EC;                                     // +0x2EC
	cIGZBuffer *buttonBuffers[4];                            // +0x2F0
	uint32_t lineGridColor;                                  // +0x300 (0x40000000: off)
	uint32_t columnGridColor;                                // +0x304
	bool outlineUse;                                         // +0x308
	uint8_t bgOpaque;                                        // +0x309
	uint32_t bgColor;                                        // +0x30C
	cIGZBuffer *bgImage;                                     // +0x310
	uint32_t unknown314;                                     // +0x314, the width of a scroll bar (subtracted in 0x009A473F and 0x009A4EBA)
	uint32_t unknown318;                                     // +0x318
	uint8_t layoutDirty;                                     // +0x31C
	SelectionStrings selected;                               // +0x320

public:
	struct Layout;   // checks the offsets, below
};

struct cGZWinFileBrowser::Layout
{
	typedef char entries_[offsetof(cGZWinFileBrowser, entries) == 0xDC ? 1 : -1];
	typedef char driveGrid_[offsetof(cGZWinFileBrowser, driveGrid) == 0xE8 ? 1 : -1];
	typedef char controlEnabled_[offsetof(cGZWinFileBrowser, controlEnabled) == 0x11C ? 1 : -1];
	typedef char order_[offsetof(cGZWinFileBrowser, order) == 0x12C ? 1 : -1];
	typedef char filterSets_[offsetof(cGZWinFileBrowser, filterSets) == 0x13C ? 1 : -1];
	typedef char driveList_[offsetof(cGZWinFileBrowser, driveList) == 0x158 ? 1 : -1];
	typedef char dialogFlags_[offsetof(cGZWinFileBrowser, dialogFlags) == 0x160 ? 1 : -1];
	typedef char currentDirectory_[offsetof(cGZWinFileBrowser, currentDirectory) == 0x170 ? 1 : -1];
	typedef char defaultSelection_[offsetof(cGZWinFileBrowser, defaultSelection) == 0x1A0 ? 1 : -1];
	typedef char columns_[offsetof(cGZWinFileBrowser, columns) == 0x1DC ? 1 : -1];
	typedef char rowHeight_[offsetof(cGZWinFileBrowser, rowHeight) == 0x224 ? 1 : -1];
	typedef char nameField_[offsetof(cGZWinFileBrowser, nameField) == 0x238 ? 1 : -1];
	typedef char driveField_[offsetof(cGZWinFileBrowser, driveField) == 0x2A4 ? 1 : -1];
	typedef char defaultFont_[offsetof(cGZWinFileBrowser, defaultFont) == 0x2C8 ? 1 : -1];
	typedef char buttonBuffers_[offsetof(cGZWinFileBrowser, buttonBuffers) == 0x2F0 ? 1 : -1];
	typedef char bgColor_[offsetof(cGZWinFileBrowser, bgColor) == 0x30C ? 1 : -1];
	typedef char layoutDirty_[offsetof(cGZWinFileBrowser, layoutDirty) == 0x31C ? 1 : -1];
	typedef char selected_[offsetof(cGZWinFileBrowser, selected) == 0x320 ? 1 : -1];
	typedef char size_[sizeof(cGZWinFileBrowser) == 0x364 ? 1 : -1];
	typedef char fileListEntry_[sizeof(FileListEntry) == 0x48 ? 1 : -1];
	typedef char filterEntry_[sizeof(FilterEntry) == 0x1C ? 1 : -1];
	typedef char driveListEntry_[sizeof(DriveListEntry) == 0x20 ? 1 : -1];
	typedef char selected_size_[sizeof(SelectionStrings) == 0x44 ? 1 : -1];
};

#endif
