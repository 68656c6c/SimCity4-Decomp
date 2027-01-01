// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinTextEdit.h"

bool RZIsPathSeparator(int c);   // 0x005F8FE0

#pragma code_seg(".text$009A367F")
bool cGZWinFileBrowser::HandleSelectionChange(uint32_t index)
{
	FileListEntry *e = entries[index];
	if (e)
	{
	switch (e->type)
	{
	case 0xBAA88501:
		{
			cRZString tmp(e->name);
			if (tmp.empty() || !RZIsPathSeparator(tmp[tmp.size() - 1]))
				tmp.push_back('\\');
			selected.type = 0;
			selected.filterValue = 0;
			selected.directory = currentDirectory;
			selected.name = tmp;
			selected.path = currentDirectory;
			selected.path.append(tmp);
		}
		break;
	case 0xBAA88502:
		{
			cRZString tmp(e->name);
			if (tmp.empty() || !RZIsPathSeparator(tmp[tmp.size() - 1]))
				tmp.push_back('\\');
			selected.type = 1;
			selected.filterValue = 0;
			selected.directory = currentDirectory;
			selected.name = tmp;
			selected.path = currentDirectory;
			selected.path.append(tmp);
		}
		break;
	case 0xBAA88503:
	case 0xBAA88513:
		{
		selected.type = 2;
		selected.filterValue = e->filterValue;
		selected.directory = currentDirectory;
		selected.name = e->name;
		selected.path = currentDirectory;
		selected.path.append(selected.name);
		if (nameEdit)
			nameEdit->SetText(selected.name.data(), selected.name.size(), false);
		}
		break;
	default:
		goto fail;
	}
	selectedRow = index;
	Selection sel;
	GetSelectionInternal(&sel);
	cGZMessage m;
	m.data1 = GetID();
	m.data3 = 0;
	m.type = 0x7ABE7203;
	m.data2 = (uint32_t)&sel;
	SendMsg(notificationTarget, m);
	return true;
	}
fail:
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$009A3867")
bool cGZWinFileBrowser::HandleSelectionDoubleClick(uint32_t index)
{
	FileListEntry *e = entries[index];
	if (e)
	{
	switch (e->type)
	{
	case 0xBAA88501:
		{
			cRZString tmp(e->name);
			if (tmp.empty() || !RZIsPathSeparator(tmp[tmp.size() - 1]))
				tmp.push_back('\\');
			selected.type = 0;
			selected.filterValue = 0;
			selected.directory = currentDirectory;
			selected.name = tmp;
			selected.path = currentDirectory;
			selected.path.append(tmp);
		}
		break;
	case 0xBAA88502:
		{
			cRZString tmp(e->name);
			if (tmp.empty() || !RZIsPathSeparator(tmp[tmp.size() - 1]))
				tmp.push_back('\\');
			selected.type = 1;
			selected.filterValue = 0;
			selected.directory = currentDirectory;
			selected.name = tmp;
			selected.path = currentDirectory;
			selected.path.append(tmp);
		}
		break;
	case 0xBAA88503:
	case 0xBAA88513:
		{
		selected.type = 2;
		selected.filterValue = e->filterValue;
		selected.directory = currentDirectory;
		selected.name = e->name;
		selected.path = currentDirectory;
		selected.path.append(selected.name);
		}
		break;
	default:
		goto fail;
	}
	Selection sel;
	GetSelectionInternal(&sel);
	cGZMessage m;
	m.data1 = GetID();
	m.type = 0x7ABE7204;
	m.data3 = 0;
	m.data2 = (uint32_t)&sel;
	SendMsg(notificationTarget, m);
	return true;
	}
fail:
	return false;
}
#pragma code_seg()
