// flags: o1
// The records of a file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

#pragma code_seg(".text$009A1EE6")
cGZWinFileBrowser::FileListEntry::FileListEntry()
	: type(0), filterValue(0), icon(0)
{
}

#pragma code_seg(".text$009A1DB8")
cGZWinFileBrowser::FileListEntry::~FileListEntry()
{
}

#pragma code_seg(".text$009A1F0F")
cGZWinFileBrowser::FilterEntry::FilterEntry()
	: value(0), icon(0)
{
}

#pragma code_seg(".text$009A1F25")
cGZWinFileBrowser::DriveListEntry::DriveListEntry()
	: type(0), icon(0), depth(0)
{
}

#pragma code_seg(".text$009A1F3C")
cGZWinFileBrowser::SelectionStrings::SelectionStrings()
{
}

#pragma code_seg(".text$009A1F5B")
cGZWinFileBrowser::SelectionStrings::~SelectionStrings()
{
}

#pragma code_seg()
