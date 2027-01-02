// flags: o1
// FileBrowserSortFunction (0x009A3FA7, FileBrowserSortFunction in the Mac build): the file browser's entry comparison (directory and file
// entries; by name or by extension, then by the other key).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

bool __cdecl GetPathExtension(const cIGZString &path, cIGZString &extension);     // 0x00918417
bool __cdecl RZStringEqual(const std::string *a, const std::string *b);   // 0x0043AB70
bool __cdecl RZStringGreater_009A3FA7(cRZString *a, cRZString *b);   // 0x0066E3A0

// (a member of cRZString in the original: `this` is in ecx)
struct cSortKey : public cRZString
{
	bool Less(cRZString *other);   // 0x009A1AB9
};

enum
{
	kFBEntryParent = 0xBAA88501,
	kFBEntryDirectory = 0xBAA88502,
	kFBEntryFile = 0xBAA88503,
	kFBEntryFile2 = 0xBAA88513
};

// a column header's sort state
enum
{
	kSortNameUp = 0,
	kSortNameDown = 1,
	kSortTypeUp = 2,
	kSortTypeDown = 3
};

// (the sort by fileSortDirection, for equal entries, and the sort by fileSortColumn are two copies
// of the same cases: the original loads the two keys in separate arms and keeps
// the last case of the first copy between them)
#pragma code_seg(".text$009A3FA7")
extern "C" int __cdecl FileBrowserSortFunction(const cGZWinFileBrowser::FileListEntry *a, const cGZWinFileBrowser::FileListEntry *b, uint32_t fileSortColumn, uint32_t fileSortDirection, uint32_t directorySort)
{
	if (a->type == kFBEntryParent)
		return 1;
	if (b->type == kFBEntryParent)
		return 0;
	uint32_t groupA = a->type & 0xF;
	uint32_t groupB = b->type & 0xF;
	if (groupA == groupB)
	{
		cRZString nameA, nameB, extA, extB;
		nameA = a->name;
		nameB = b->name;
		GetPathExtension(a->name, extA);
		GetPathExtension(b->name, extB);
		nameA.MakeLower();
		nameB.MakeLower();
		extA.MakeLower();
		extB.MakeLower();
		uint32_t type = a->type;
		if (type == kFBEntryDirectory)
		{
			if (directorySort == 0 || directorySort == 2)
				return static_cast<cSortKey &>(nameA).Less(&nameB);
			return RZStringGreater_009A3FA7(&nameA, &nameB);
		}
		if (type == kFBEntryFile || type == kFBEntryFile2)
		{
			if ((RZStringEqual(&nameA, &nameB) && (fileSortColumn == kSortNameUp || fileSortColumn == kSortNameDown))
				|| (RZStringEqual(&extA, &extB) && (fileSortColumn == kSortTypeUp || fileSortColumn == kSortTypeDown)))
			{
				switch (fileSortDirection)
				{
				case kSortNameUp:
					return static_cast<cSortKey &>(nameA).Less(&nameB);
				case kSortNameDown:
					return RZStringGreater_009A3FA7(&nameA, &nameB);
				case kSortTypeUp:
					return static_cast<cSortKey &>(extA).Less(&extB);
				case kSortTypeDown:
					return RZStringGreater_009A3FA7(&extA, &extB);
				}
			}
			else
			{
				switch (fileSortColumn)
				{
				case kSortNameUp:
					return static_cast<cSortKey &>(nameA).Less(&nameB);
				case kSortNameDown:
					return RZStringGreater_009A3FA7(&nameA, &nameB);
				case kSortTypeUp:
					return static_cast<cSortKey &>(extA).Less(&extB);
				case kSortTypeDown:
					return RZStringGreater_009A3FA7(&extA, &extB);
				}
			}
		}
		return 0;
	}
	if (directorySort == 0 || directorySort == 1)
		return groupA < groupB;
	return groupB < groupA;
}
#pragma code_seg()
