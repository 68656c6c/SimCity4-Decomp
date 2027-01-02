// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cRZDirectory.h"

// The kinds EnumDrives_009A330C reports. The type and its names are inferred: with std::list<uint32_t> the list
// ctor/dtor calls bind to other copies (0x0093F7EB, 0x0096EDBC), so the element is a distinct 4-byte type.
enum eDriveKind_009A330C
{
	kDriveKind1 = 1,
	kDriveKind2 = 2,
	kDriveKind3 = 3,
	kDriveKind5 = 5
};
void __cdecl EnumDrives_009A330C(std::list<cRZString> *names, std::list<eDriveKind_009A330C> *types);   // 0x0091B585 (name inferred)

#pragma code_seg(".text$009A330C")
bool cGZWinFileBrowser::Slot93()
{
	cRZDirectory dir(cRZString(), false, false, false);
	std::list<cRZString> names;
	std::list<eDriveKind_009A330C> types;
	EnumDrives_009A330C(&names, &types);
	std::list<cRZString>::iterator name = names.begin();
	std::list<cRZString>::iterator end = names.end();
	std::list<eDriveKind_009A330C>::iterator type = types.begin();
	for (; name != end; ++name, ++type)
	{
		DriveListEntry *entry = new DriveListEntry;
		switch (*type)
		{
		case kDriveKind1:
			entry->type = 0;
			entry->icon = iconBuffers[3];
			entry->depth = 0;
			break;
		case kDriveKind2:
			entry->type = 1;
			entry->icon = iconBuffers[6];
			entry->depth = 0;
			break;
		case kDriveKind3:
			entry->type = 2;
			entry->icon = iconBuffers[5];
			entry->depth = 0;
			break;
		case kDriveKind5:
			entry->type = 3;
			entry->icon = iconBuffers[4];
			entry->depth = 0;
			break;
		default:
			entry->type = 4;
			entry->icon = iconBuffers[3];
			entry->depth = 0;
			break;
		}
		const cRZString &text = *name;
		if (text.size() >= 2)
		{
			entry->name.assign(text.begin(), text.begin() + 2);
			driveList.push_back(entry);
		}
	}
	return true;
}
#pragma code_seg()
