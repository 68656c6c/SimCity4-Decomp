// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <vector>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

extern const char *gFBStr1;   // 0x00B17B0C
extern const char *gFBStr2;   // 0x00B17B14
extern "C" int __cdecl FileBrowserSortFunction(const cGZWinFileBrowser::FileListEntry *a, const cGZWinFileBrowser::FileListEntry *b, uint32_t fileSortColumn, uint32_t fileSortDirection, uint32_t directorySort);   // 0x009A3FA7
#pragma code_seg(".text$009A57C4")
cGZWinFileBrowser::cGZWinFileBrowser()
	: driveGrid(0), driveListGrid(0), driveListButton(0), parentDirectoryButton(0), newDirectoryButton(0), fileGrid(0), nameEdit(0),
	  filterCombo(0), okButton(0), cancelButton(0), lookInLabel(0), fileNameLabel(0), fileTypeLabel(0),
	  currentFilterSet(0), filterCaseSensitive(false), dialogFlags(0xD), gutter0(0), gutter1(0), gutter2(0), selectionId(0), selectedDrive(0),
	  parentDirectoryText(gFBStr1), newDirectoryName(gFBStr2),
	  rowHeight(0x14), columnCount(0), selectedRow(0), driveListSize(8), driveRowCount(0),
	  defaultFont(0), unknown2E8(0x14), unknown2EC(0x14), lineGridColor(0), columnGridColor(0),
	  outlineUse(false), bgColor(0xFFFFFFFF), bgOpaque(0), bgImage(0), unknown314(0x14), unknown318(0x14), layoutDirty(0)
{
	for (int i = 0; i < 13; ++i)
		controlEnabled[i] = 1;
	for (int j = 0; j < 7; ++j)
		iconBuffers[j] = 0;
	for (int k = 0; k < 4; ++k)
		buttonBuffers[k] = 0;
	columns[0].visible = 1; columns[0].order = 0; columns[0].width = 10;
	columns[1].visible = 1; columns[1].order = 2; columns[1].width = 10;
	columns[2].visible = 0; columns[2].order = -1; columns[2].width = 10;
	columns[3].visible = 0; columns[3].order = -1; columns[3].width = 10;
	columns[4].visible = 0; columns[4].order = -1; columns[4].width = 10;
	columns[5].visible = 1; columns[5].order = 1; columns[5].width = 2;
	order.fileSortDirection = 2;
	order.compare = FileBrowserSortFunction;
	order.fileSortColumn = 0;
	order.directorySort = 0;
	nameField.wrap = 0;
	typeField.wrap = 0;
	iconField.wrap = 0;
	driveField.wrap = 0;
	selected.path.AddRef();
	selected.directory.AddRef();
	selected.name.AddRef();
}
#pragma code_seg()
struct cFSV : std::vector<std::vector<uint32_t> >
{
	void Resize(size_t n, const std::vector<uint32_t> &x);
};
#pragma code_seg(".text$009A577B")
void cFSV::Resize(size_t n, const std::vector<uint32_t> &x)
{
	if (n < size())
		erase(begin() + n, end());
	else
		insert(end(), n - size(), x);
}
#pragma code_seg()
